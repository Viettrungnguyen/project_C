/*
 * BAI 36 - DOC HAI DIEM VA TINH KHOANG CACH
 *
 * Bien dich (GCC): gcc ktltbai36.c -o ktltbai36 -lm
 * Dat input-bai36.txt cung thu muc voi chuong trinh truoc khi chay.
 */

#include <math.h>
#include <stdio.h>

typedef struct {
    char ten;
    double x;
    double y;
} Diem;

/* Doc lan luot hai diem tu tep van ban. */
int docHaiDiem(const char *tenTep, Diem *a, Diem *b)
{
    FILE *tep = fopen(tenTep, "r");

    if (tep == NULL) {
        return 0;
    }

    if (fscanf(tep, " %c%lf%lf", &a->ten, &a->x, &a->y) != 3 ||
        fscanf(tep, " %c%lf%lf", &b->ten, &b->x, &b->y) != 3) {
        fclose(tep);
        return 0;
    }

    fclose(tep);
    return 1;
}

/* Tinh khoang cach Euclid giua hai diem. */
double tinhKhoangCach(Diem a, Diem b)
{
    double dx = b.x - a.x;
    double dy = b.y - a.y;

    return sqrt(dx * dx + dy * dy);
}

/* Ghi hai diem va khoang cach theo dung dinh dang cua de bai. */
int ghiKetQua(const char *tenTep, Diem a, Diem b, double khoangCach)
{
    FILE *tep = fopen(tenTep, "w");

    if (tep == NULL) {
        return 0;
    }

    fprintf(tep, "%c(%g; %g)\n", a.ten, a.x, a.y);
    fprintf(tep, "%c(%g; %g)\n", b.ten, b.x, b.y);
    fprintf(tep, "%c%c = %.2f\n", a.ten, b.ten, khoangCach);

    if (fclose(tep) != 0) {
        return 0;
    }
    return 1;
}

int main(void)
{
    const char *tepDauVao = "input-bai36.txt";
    const char *tepDauRa = "output-bai36.txt";
    Diem a;
    Diem b;
    double khoangCach;

    if (!docHaiDiem(tepDauVao, &a, &b)) {
        printf("Khong the doc tep %s hoac tep sai dinh dang.\n", tepDauVao);
        return 1;
    }

    khoangCach = tinhKhoangCach(a, b);

    if (!ghiKetQua(tepDauRa, a, b, khoangCach)) {
        printf("Khong the ghi tep %s.\n", tepDauRa);
        return 1;
    }

    printf("Da tinh %c%c = %.2f va ghi ket qua vao %s.\n",
           a.ten, b.ten, khoangCach, tepDauRa);
    return 0;
}
