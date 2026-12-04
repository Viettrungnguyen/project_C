/* Bai 38 - Dan toan bo ma vao Programiz C va bam Run. */
#include <stdio.h>

typedef struct {
    char maSinhVien[20];
    char hoTen[100];
    double diemTrungBinh;
} SinhVien;

int taoTepMau(const char *tenTep)
{
    const SinhVien danhSach[] = {
        {"SV01", "Nguyen Van An", 7.50},
        {"SV02", "Tran Thi Binh", 8.00},
        {"SV03", "Le Minh Chau", 9.00}
    };
    const size_t soLuong = sizeof(danhSach) / sizeof(danhSach[0]);
    FILE *tep = fopen(tenTep, "wb");
    int thanhCong;

    if (tep == NULL) {
        return 0;
    }

    thanhCong = fwrite(danhSach, sizeof(SinhVien), soLuong, tep) == soLuong;
    return fclose(tep) == 0 && thanhCong;
}

/* Dem so ban ghi tu kich thuoc tep da duoc ghi. */
long demSinhVien(FILE *tep)
{
    const long kichThuocBanGhi = (long)sizeof(SinhVien);
    long soByte;

    if (fseek(tep, 0L, SEEK_END) != 0) {
        return -1;
    }

    soByte = ftell(tep);
    if (soByte < 0 || soByte % kichThuocBanGhi != 0) {
        return -1;
    }

    return soByte / kichThuocBanGhi;
}

int docSinhVienThuM(FILE *tep, long m, SinhVien *sinhVien)
{
    long viTri = (m - 1) * (long)sizeof(SinhVien);

    return fseek(tep, viTri, SEEK_SET) == 0 &&
           fread(sinhVien, sizeof(SinhVien), 1, tep) == 1;
}

int suaSinhVienThuM(FILE *tep, long m, const SinhVien *sinhVien)
{
    long viTri = (m - 1) * (long)sizeof(SinhVien);

    return fseek(tep, viTri, SEEK_SET) == 0 &&
           fwrite(sinhVien, sizeof(SinhVien), 1, tep) == 1;
}

void inSinhVien(const SinhVien *sinhVien)
{
    printf("Ma sinh vien: %s\n", sinhVien->maSinhVien);
    printf("Ho va ten: %s\n", sinhVien->hoTen);
    printf("Diem trung binh: %.2f\n", sinhVien->diemTrungBinh);
}

int main(void)
{
    const char *tenTep = "sinhvien.dat";
    const long m = 2;             /* Vi tri tinh tu 1. */
    const double diemMoi = 8.75;  /* Co the doi de chay thu. */
    SinhVien sinhVien;
    FILE *tep;
    long soLuong;

    if (!taoTepMau(tenTep)) {
        fprintf(stderr, "Khong tao duoc tep %s.\n", tenTep);
        return 1;
    }

    tep = fopen(tenTep, "r+b");
    if (tep == NULL) {
        fprintf(stderr, "Khong mo duoc tep %s.\n", tenTep);
        return 1;
    }

    soLuong = demSinhVien(tep);
    if (soLuong < 0) {
        fprintf(stderr, "Khong dem duoc so sinh vien trong tep.\n");
        fclose(tep);
        return 1;
    }
    printf("Tep %s co %ld sinh vien.\n", tenTep, soLuong);

    if (m < 1 || m > soLuong || !(diemMoi >= 0.0 && diemMoi <= 10.0)) {
        fprintf(stderr, "Vi tri hoac diem moi khong hop le.\n");
        fclose(tep);
        return 1;
    }
    if (!docSinhVienThuM(tep, m, &sinhVien)) {
        fprintf(stderr, "Khong doc duoc sinh vien thu %ld.\n", m);
        fclose(tep);
        return 1;
    }

    printf("\nSinh vien thu %ld truoc khi sua\n", m);
    inSinhVien(&sinhVien);

    sinhVien.diemTrungBinh = diemMoi;
    /* docSinhVienThuM goi fseek truoc khi chuyen tu ghi sang doc. */
    if (!suaSinhVienThuM(tep, m, &sinhVien) ||
        !docSinhVienThuM(tep, m, &sinhVien)) {
        fprintf(stderr, "Khong cap nhat hoac doc lai duoc sinh vien.\n");
        fclose(tep);
        return 1;
    }

    if (fclose(tep) != 0) {
        fprintf(stderr, "Loi khi dong tep %s.\n", tenTep);
        return 1;
    }

    printf("\nSinh vien thu %ld doc lai tu tep sau khi sua\n", m);
    inSinhVien(&sinhVien);
    return 0;
}
