/*
 * Bai 38 - Phien ban khong tach ham
 * Toan bo xu ly nam trong main de de theo doi luong chuong trinh.
 */

#include <stdio.h>

#define DO_DAI_MA 20
#define DO_DAI_HO_TEN 100

typedef struct {
    char maSinhVien[DO_DAI_MA];
    char hoTen[DO_DAI_HO_TEN];
    double diemTrungBinh;
} SinhVien;

int main(void)
{
    const char *tenTep = "sinhvien.dat";
    FILE *tep;
    SinhVien sinhVien;
    char nhapTiep = 'c';
    int soLuong = 0;
    int m;
    long kichThuocTep;
    long viTri;

    tep = fopen(tenTep, "wb");
    if (tep == NULL) {
        printf("Khong the tao tep %s.\n", tenTep);
        return 1;
    }

    while (nhapTiep == 'c' || nhapTiep == 'C') {
        printf("\n--- Sinh vien thu %d ---\n", soLuong + 1);
        printf("Ma sinh vien: ");
        if (scanf("%19s", sinhVien.maSinhVien) != 1) {
            fclose(tep);
            return 1;
        }

        printf("Ho va ten: ");
        if (scanf(" %99[^\n]", sinhVien.hoTen) != 1) {
            fclose(tep);
            return 1;
        }

        do {
            printf("Diem trung binh (0-10): ");
            if (scanf("%lf", &sinhVien.diemTrungBinh) != 1) {
                fclose(tep);
                return 1;
            }
        } while (sinhVien.diemTrungBinh < 0.0 ||
                 sinhVien.diemTrungBinh > 10.0);

        if (fwrite(&sinhVien, sizeof(SinhVien), 1, tep) != 1) {
            printf("Khong ghi duoc sinh vien vao tep.\n");
            fclose(tep);
            return 1;
        }
        ++soLuong;

        do {
            printf("Nhap them sinh vien? (c/k): ");
            if (scanf(" %c", &nhapTiep) != 1) {
                fclose(tep);
                return 1;
            }
        } while (nhapTiep != 'c' && nhapTiep != 'C' &&
                 nhapTiep != 'k' && nhapTiep != 'K');
    }

    if (fclose(tep) != 0) {
        printf("Loi khi dong tep %s.\n", tenTep);
        return 1;
    }

    tep = fopen(tenTep, "rb");
    if (tep == NULL || fseek(tep, 0L, SEEK_END) != 0) {
        printf("Khong the doc tep %s.\n", tenTep);
        if (tep != NULL) {
            fclose(tep);
        }
        return 1;
    }

    kichThuocTep = ftell(tep);
    if (kichThuocTep < 0 || kichThuocTep % (long)sizeof(SinhVien) != 0) {
        printf("Tep %s khong hop le.\n", tenTep);
        fclose(tep);
        return 1;
    }
    soLuong = (int)(kichThuocTep / (long)sizeof(SinhVien));
    printf("\nTep %s co %d sinh vien.\n", tenTep, soLuong);

    do {
        printf("Nhap vi tri sinh vien m can sua (1-%d): ", soLuong);
        if (scanf("%d", &m) != 1) {
            fclose(tep);
            return 1;
        }
    } while (m < 1 || m > soLuong);

    viTri = (long)(m - 1) * (long)sizeof(SinhVien);
    if (fseek(tep, viTri, SEEK_SET) != 0 ||
        fread(&sinhVien, sizeof(SinhVien), 1, tep) != 1) {
        printf("Khong doc duoc sinh vien thu %d.\n", m);
        fclose(tep);
        return 1;
    }
    fclose(tep);

    printf("\nThong tin sinh vien thu %d:\n", m);
    printf("Ma sinh vien   : %s\n", sinhVien.maSinhVien);
    printf("Ho va ten      : %s\n", sinhVien.hoTen);
    printf("Diem trung binh: %.2f\n", sinhVien.diemTrungBinh);

    do {
        printf("Nhap diem trung binh moi (0-10): ");
        if (scanf("%lf", &sinhVien.diemTrungBinh) != 1) {
            return 1;
        }
    } while (sinhVien.diemTrungBinh < 0.0 ||
             sinhVien.diemTrungBinh > 10.0);

    tep = fopen(tenTep, "r+b");
    if (tep == NULL || fseek(tep, viTri, SEEK_SET) != 0 ||
        fwrite(&sinhVien, sizeof(SinhVien), 1, tep) != 1) {
        printf("Khong cap nhat duoc sinh vien thu %d.\n", m);
        if (tep != NULL) {
            fclose(tep);
        }
        return 1;
    }
    fclose(tep);

    printf("\nDa sua diem. Thong tin moi:\n");
    printf("Ma sinh vien   : %s\n", sinhVien.maSinhVien);
    printf("Ho va ten      : %s\n", sinhVien.hoTen);
    printf("Diem trung binh: %.2f\n", sinhVien.diemTrungBinh);
    return 0;
}
