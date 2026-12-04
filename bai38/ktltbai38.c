/*
 * BAI 38 - QUAN LY SINH VIEN BANG TEP NHI PHAN
 *
 * Bien dich (GCC): gcc ktltbai38.c -o ktltbai38
 * Chuong trinh tao moi tep sinhvien.dat sau moi lan chay.
 */

#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DO_DAI_MA 20
#define DO_DAI_HO_TEN 100
#define DO_DAI_BO_DEM 128

typedef struct {
    char maSinhVien[DO_DAI_MA];
    char hoTen[DO_DAI_HO_TEN];
    double diemTrungBinh;
} SinhVien;

/* Xoa ky tu xuong dong do fgets luu lai. */
void xoaXuongDong(char *chuoi)
{
    chuoi[strcspn(chuoi, "\r\n")] = '\0';
}

/* Doc mot dong khong rong. Neu dong qua dai, phan du se bi loai bo. */
int nhapChuoi(const char *loiNhac, char *ketQua, size_t kichThuoc)
{
    char boDem[DO_DAI_BO_DEM];
    int kyTu;

    for (;;) {
        printf("%s", loiNhac);
        if (fgets(boDem, sizeof(boDem), stdin) == NULL) {
            return 0;
        }

        if (strchr(boDem, '\n') == NULL && !feof(stdin)) {
            do {
                kyTu = getchar();
            } while (kyTu != '\n' && kyTu != EOF);
        }

        xoaXuongDong(boDem);
        if (boDem[0] == '\0') {
            printf("Khong duoc de trong. Vui long nhap lai.\n");
            continue;
        }
        if (strlen(boDem) >= kichThuoc) {
            printf("Du lieu qua dai (toi da %zu ky tu). Vui long nhap lai.\n",
                   kichThuoc - 1);
            continue;
        }

        strcpy(ketQua, boDem);
        return 1;
    }
}

/* Doc mot so thuc trong doan [nhoNhat, lonNhat]. */
int nhapSoThuc(const char *loiNhac, double nhoNhat, double lonNhat,
               double *ketQua)
{
    char boDem[DO_DAI_BO_DEM];
    char *viTriKetThuc;
    double giaTri;

    for (;;) {
        printf("%s", loiNhac);
        if (fgets(boDem, sizeof(boDem), stdin) == NULL) {
            return 0;
        }

        giaTri = strtod(boDem, &viTriKetThuc);
        while (isspace((unsigned char)*viTriKetThuc)) {
            ++viTriKetThuc;
        }

        if (viTriKetThuc == boDem || *viTriKetThuc != '\0' ||
            !isfinite(giaTri) ||
            giaTri < nhoNhat || giaTri > lonNhat) {
            printf("Gia tri phai nam trong doan %.0f den %.0f.\n",
                   nhoNhat, lonNhat);
            continue;
        }

        *ketQua = giaTri;
        return 1;
    }
}

/* Doc mot so nguyen trong doan [nhoNhat, lonNhat]. */
int nhapSoNguyen(const char *loiNhac, int nhoNhat, int lonNhat, int *ketQua)
{
    char boDem[DO_DAI_BO_DEM];
    char *viTriKetThuc;
    long giaTri;

    for (;;) {
        printf("%s", loiNhac);
        if (fgets(boDem, sizeof(boDem), stdin) == NULL) {
            return 0;
        }

        giaTri = strtol(boDem, &viTriKetThuc, 10);
        while (isspace((unsigned char)*viTriKetThuc)) {
            ++viTriKetThuc;
        }

        if (viTriKetThuc == boDem || *viTriKetThuc != '\0' ||
            giaTri < nhoNhat || giaTri > lonNhat) {
            printf("Gia tri phai la so nguyen tu %d den %d.\n",
                   nhoNhat, lonNhat);
            continue;
        }

        *ketQua = (int)giaTri;
        return 1;
    }
}

/* Hoi nguoi dung co muon nhap them sinh vien hay khong. */
int hoiNhapTiep(void)
{
    char traLoi[DO_DAI_BO_DEM];

    for (;;) {
        printf("Nhap them sinh vien? (c/k): ");
        if (fgets(traLoi, sizeof(traLoi), stdin) == NULL) {
            return 0;
        }

        if (tolower((unsigned char)traLoi[0]) == 'c') {
            return 1;
        }
        if (tolower((unsigned char)traLoi[0]) == 'k') {
            return 0;
        }
        printf("Chi nhap c (co) hoac k (khong).\n");
    }
}

/* Nhap danh sach va ghi tung cau truc SinhVien vao tep nhi phan. */
int nhapVaGhiDanhSach(const char *tenTep)
{
    FILE *tep = fopen(tenTep, "wb");
    SinhVien sinhVien;
    int soLuong = 0;
    int nhapTiep = 1;

    if (tep == NULL) {
        return -1;
    }

    while (nhapTiep) {
        printf("\n--- Sinh vien thu %d ---\n", soLuong + 1);
        if (!nhapChuoi("Ma sinh vien: ", sinhVien.maSinhVien,
                       sizeof(sinhVien.maSinhVien)) ||
            !nhapChuoi("Ho va ten: ", sinhVien.hoTen,
                       sizeof(sinhVien.hoTen)) ||
            !nhapSoThuc("Diem trung binh (0-10): ", 0.0, 10.0,
                        &sinhVien.diemTrungBinh)) {
            fclose(tep);
            return -1;
        }

        if (fwrite(&sinhVien, sizeof(SinhVien), 1, tep) != 1) {
            fclose(tep);
            return -1;
        }
        ++soLuong;
        nhapTiep = hoiNhapTiep();
    }

    if (fclose(tep) != 0) {
        return -1;
    }
    return soLuong;
}

/* Dem so ban ghi bang kich thuoc tep chia kich thuoc mot SinhVien. */
int demSinhVien(const char *tenTep)
{
    FILE *tep = fopen(tenTep, "rb");
    long kichThuocTep;

    if (tep == NULL || fseek(tep, 0L, SEEK_END) != 0) {
        if (tep != NULL) {
            fclose(tep);
        }
        return -1;
    }

    kichThuocTep = ftell(tep);
    fclose(tep);

    if (kichThuocTep < 0 || kichThuocTep % (long)sizeof(SinhVien) != 0) {
        return -1;
    }
    return (int)(kichThuocTep / (long)sizeof(SinhVien));
}

/* Doc sinh vien thu m, trong do m duoc dem tu 1. */
int docSinhVienThuM(const char *tenTep, int m, SinhVien *sinhVien)
{
    FILE *tep = fopen(tenTep, "rb");
    long viTri = (long)(m - 1) * (long)sizeof(SinhVien);
    int thanhCong;

    if (tep == NULL) {
        return 0;
    }

    thanhCong = fseek(tep, viTri, SEEK_SET) == 0 &&
                 fread(sinhVien, sizeof(SinhVien), 1, tep) == 1;
    fclose(tep);
    return thanhCong;
}

/* Ghi de ban ghi thu m bang thong tin moi. */
int suaSinhVienThuM(const char *tenTep, int m, const SinhVien *sinhVien)
{
    FILE *tep = fopen(tenTep, "r+b");
    long viTri = (long)(m - 1) * (long)sizeof(SinhVien);
    int thanhCong;

    if (tep == NULL) {
        return 0;
    }

    thanhCong = fseek(tep, viTri, SEEK_SET) == 0 &&
                 fwrite(sinhVien, sizeof(SinhVien), 1, tep) == 1;
    if (fclose(tep) != 0) {
        thanhCong = 0;
    }
    return thanhCong;
}

void xuatSinhVien(const SinhVien *sinhVien)
{
    printf("Ma sinh vien   : %s\n", sinhVien->maSinhVien);
    printf("Ho va ten      : %s\n", sinhVien->hoTen);
    printf("Diem trung binh: %.2f\n", sinhVien->diemTrungBinh);
}

int main(void)
{
    const char *tenTep = "sinhvien.dat";
    SinhVien sinhVien;
    int soLuong;
    int m;
    double diemMoi;

    soLuong = nhapVaGhiDanhSach(tenTep);
    if (soLuong < 0) {
        printf("Khong the tao hoac ghi tep %s.\n", tenTep);
        return 1;
    }

    soLuong = demSinhVien(tenTep);
    if (soLuong <= 0) {
        printf("Tep khong co sinh vien hoac tep khong hop le.\n");
        return 1;
    }
    printf("\nTep %s co %d sinh vien.\n", tenTep, soLuong);

    if (!nhapSoNguyen("Nhap vi tri sinh vien m can sua: ", 1, soLuong, &m) ||
        !docSinhVienThuM(tenTep, m, &sinhVien)) {
        printf("Khong the doc sinh vien can sua.\n");
        return 1;
    }

    printf("\nThong tin sinh vien thu %d:\n", m);
    xuatSinhVien(&sinhVien);

    if (!nhapSoThuc("Nhap diem trung binh moi (0-10): ", 0.0, 10.0,
                    &diemMoi)) {
        printf("Khong doc duoc diem moi.\n");
        return 1;
    }

    sinhVien.diemTrungBinh = diemMoi;
    if (!suaSinhVienThuM(tenTep, m, &sinhVien)) {
        printf("Khong the cap nhat tep %s.\n", tenTep);
        return 1;
    }

    printf("\nThong tin sau khi sua:\n");
    xuatSinhVien(&sinhVien);
    return 0;
}
