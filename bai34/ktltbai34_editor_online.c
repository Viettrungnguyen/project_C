/* Bai 34 - Dan ma vao Programiz C, bam Run va nhap x. */
#include <stdio.h>

int taoTepMau(const char *tenTep)
{
    const double daySo[] = {1.5, 2.5, 3.5};
    const size_t n = sizeof(daySo) / sizeof(daySo[0]);
    FILE *tep = fopen(tenTep, "wb");
    int thanhCong;

    if (tep == NULL) {
        return 0;
    }

    thanhCong = fwrite(daySo, sizeof(daySo[0]), n, tep) == n;
    return fclose(tep) == 0 && thanhCong;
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
    double x, trungBinh;

    if (!taoTepMau(tenTep)) {
        fprintf(stderr, "Khong tao duoc tep %s.\n", tenTep);
        return 1;
    }

    printf("Day so doc tu tep:");
    if (!docVaInDaySo(tenTep, &trungBinh)) {
        fprintf(stderr, "Khong doc duoc day so trong tep.\n");
        return 1;
    }
    printf("Trung binh cong: %.10g\n", trungBinh);

    printf("Nhap so thuc x can them: ");
    fflush(stdout);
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
