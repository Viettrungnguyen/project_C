/*
 * Bai 36 - Phien ban khong tach ham
 * Bien dich (GCC): gcc ktltbai36-khong-tach-ham.c -o ktltbai36 -lm
 */

#include <math.h>
#include <stdio.h>

int main(void)
{
    const char *tepDauVao = "input-bai36.txt";
    const char *tepDauRa = "output-bai36.txt";
    FILE *tep;
    char tenA;
    char tenB;
    double xA;
    double yA;
    double xB;
    double yB;
    double dx;
    double dy;
    double khoangCach;

    tep = fopen(tepDauVao, "r");
    if (tep == NULL) {
        printf("Khong the mo tep %s.\n", tepDauVao);
        return 1;
    }

    if (fscanf(tep, " %c%lf%lf", &tenA, &xA, &yA) != 3 ||
        fscanf(tep, " %c%lf%lf", &tenB, &xB, &yB) != 3) {
        printf("Tep %s sai dinh dang.\n", tepDauVao);
        fclose(tep);
        return 1;
    }
    fclose(tep);

    dx = xB - xA;
    dy = yB - yA;
    khoangCach = sqrt(dx * dx + dy * dy);

    tep = fopen(tepDauRa, "w");
    if (tep == NULL) {
        printf("Khong the mo tep %s de ghi.\n", tepDauRa);
        return 1;
    }

    fprintf(tep, "%c(%g; %g)\n", tenA, xA, yA);
    fprintf(tep, "%c(%g; %g)\n", tenB, xB, yB);
    fprintf(tep, "%c%c = %.2f\n", tenA, tenB, khoangCach);

    if (fclose(tep) != 0) {
        printf("Loi khi dong tep %s.\n", tepDauRa);
        return 1;
    }

    printf("Da ghi ket qua vao %s.\n", tepDauRa);
    return 0;
}
