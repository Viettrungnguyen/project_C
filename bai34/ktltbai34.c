/* Bai 34 - Ghi, doc va them so thuc trong tep nhi phan. */
#include <stdio.h>

int nhapVaGhiDaySo(const char *tenTep, int n)
{
    FILE *tep = fopen(tenTep, "wb");
    double so;
    int i;

    if (tep == NULL) {
        return 0;
    }

    for (i = 0; i < n; ++i) {
        printf("Nhap so thu %d: ", i + 1);
        if (scanf("%lf", &so) != 1 ||
            fwrite(&so, sizeof(so), 1, tep) != 1) {
            fclose(tep);
            return 0;
        }
    }

    return fclose(tep) == 0;
}

int docVaInDaySo(const char *tenTep, double *trungBinh)
{
    FILE *tep = fopen(tenTep, "rb");
    double so;
    long double tong = 0.0L;
    size_t soLuong = 0;
    int thanhCong;

    if (tep == NULL) {
        return 0;
    }

    while (fread(&so, sizeof(so), 1, tep) == 1) {
        printf(" %.10g", so);
        tong += so;
        ++soLuong;
    }
    putchar('\n');

    thanhCong = !ferror(tep) && soLuong > 0;
    if (fclose(tep) != 0 || !thanhCong) {
        return 0;
    }

    *trungBinh = (double)(tong / soLuong);
    return 1;
}

int themSoVaoCuoiTep(const char *tenTep, double x)
{
    FILE *tep = fopen(tenTep, "ab");
    int thanhCong;

    if (tep == NULL) {
        return 0;
    }

    thanhCong = fwrite(&x, sizeof(x), 1, tep) == 1;
    return fclose(tep) == 0 && thanhCong;
}

int main(void)
{
    const char *tenTep = "sothuc.dat";
    int n;
    double x, trungBinh;

    printf("Nhap so luong so thuc n: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        fprintf(stderr, "n phai la so nguyen duong.\n");
        return 1;
    }

    if (!nhapVaGhiDaySo(tenTep, n)) {
        fprintf(stderr, "Loi khi nhap hoac ghi day so.\n");
        return 1;
    }

    printf("Day so doc tu tep:");
    if (!docVaInDaySo(tenTep, &trungBinh)) {
        fprintf(stderr, "Khong doc duoc day so trong tep.\n");
        return 1;
    }
    printf("Trung binh cong: %.10g\n", trungBinh);

    printf("Nhap so thuc x can them: ");
    if (scanf("%lf", &x) != 1) {
        fprintf(stderr, "x khong hop le.\n");
        return 1;
    }

    if (!themSoVaoCuoiTep(tenTep, x)) {
        fprintf(stderr, "Khong them duoc x vao cuoi tep.\n");
        return 1;
    }

    printf("Day so doc lai sau khi them %.10g:", x);
    if (!docVaInDaySo(tenTep, &trungBinh)) {
        fprintf(stderr, "Khong doc lai duoc day so trong tep.\n");
        return 1;
    }
    return 0;
}
