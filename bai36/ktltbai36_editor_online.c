/* Bai 36 - Dan toan bo ma vao Programiz C va bam Run. */
#include <math.h>
#include <stdio.h>

int taoTepMau(const char *tenTep)
{
    FILE *tep = fopen(tenTep, "w");
    int thanhCong;

    if (tep == NULL) {
        return 0;
    }

    thanhCong = fputs("A  2.5  4\nB  3  5\n", tep) != EOF;
    return fclose(tep) == 0 && thanhCong;
}

int tinhVaGhiKetQua(const char *tepDauVao, const char *tepDauRa)
{
    FILE *tep = fopen(tepDauVao, "r");
    char tenA, tenB;
    double xA, yA, xB, yB;
    double dx, dy, khoangCach;
    int thanhCong;

    if (tep == NULL) {
        return 0;
    }

    thanhCong = fscanf(tep, " %c%lf%lf", &tenA, &xA, &yA) == 3 &&
                fscanf(tep, " %c%lf%lf", &tenB, &xB, &yB) == 3;
    fclose(tep);
    if (!thanhCong) {
        return 0;
    }

    dx = xB - xA;
    dy = yB - yA;
    khoangCach = sqrt(dx * dx + dy * dy);

    tep = fopen(tepDauRa, "w");
    if (tep == NULL) {
        return 0;
    }

    thanhCong = fprintf(tep, "%c(%g; %g)\n%c(%g; %g)\n%c%c = %.2f\n",
                        tenA, xA, yA, tenB, xB, yB, tenA, tenB,
                        khoangCach) >= 0;
    return fclose(tep) == 0 && thanhCong;
}

int inNoiDungTep(const char *tenTep)
{
    FILE *tep = fopen(tenTep, "r");
    char dong[128];
    int thanhCong = 1;

    if (tep == NULL) {
        return 0;
    }

    while (fgets(dong, sizeof(dong), tep) != NULL) {
        if (fputs(dong, stdout) == EOF) {
            thanhCong = 0;
            break;
        }
    }

    thanhCong = thanhCong && !ferror(tep);
    return fclose(tep) == 0 && thanhCong;
}

int main(void)
{
    const char *tepDauVao = "input-bai36.txt";
    const char *tepDauRa = "output-bai36.txt";

    if (!taoTepMau(tepDauVao)) {
        fprintf(stderr, "Khong tao duoc tep %s.\n", tepDauVao);
        return 1;
    }
    if (!tinhVaGhiKetQua(tepDauVao, tepDauRa)) {
        fprintf(stderr, "Loi khi doc %s hoac ghi %s.\n", tepDauVao, tepDauRa);
        return 1;
    }
    if (!inNoiDungTep(tepDauRa)) {
        fprintf(stderr, "Khong in duoc noi dung tep %s.\n", tepDauRa);
        return 1;
    }

    return 0;
}
