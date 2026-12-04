/* Bài 35. Ghi, đọc và tính trung bình cộng dãy số nguyên trong tệp văn bản. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

/* Nhập đủ n số vào mảng trước khi mở tệp để ghi. */
int nhapDaySo(int daySo[], int n)
{
    int i;

    /* Truyền địa chỉ từng ô để scanf lưu số nhập vào đúng chỗ. */
    for (i = 0; i < n; ++i) {
        printf("Nhap so nguyen thu %d: ", i + 1);
        fflush(stdout);
        if (scanf("%d", &daySo[i]) != 1) {
            return 0;
        }
    }
    return 1;
}

/* Tạo tệp văn bản gồm hai dòng. Trả về 1 nếu ghi và đóng tệp thành công. */
int ghiDaySo(const char *tenTep, const int daySo[], int n)
{
    FILE *tep = fopen(tenTep, "w");
    int i;
    int thanhCong;

    if (tep == NULL) {
        return 0;
    }

    /* Dòng đầu chứa n. Từ số thứ hai trở đi, thêm một dấu cách trước số. */
    thanhCong = fprintf(tep, "%d\n", n) >= 0;
    for (i = 0; i < n && thanhCong; ++i) {
        thanhCong = fprintf(tep, "%s%d", i == 0 ? "" : " ", daySo[i]) >= 0;
    }
    /* Kết thúc dòng thứ hai và kiểm tra cả kết quả đóng tệp. */
    thanhCong = thanhCong && fputc('\n', tep) != EOF;
    return fclose(tep) == 0 && thanhCong;
}

/* Mở lại tệp đã ghi, in dãy và trả trung bình cộng qua con trỏ trungBinh. */
int docVaInDaySo(const char *tenTep, double *trungBinh)
{
    FILE *tep = fopen(tenTep, "r");
    long double tong = 0.0L;
    int n, so, i;

    if (tep == NULL) {
        return 0;
    }
    /* Số đầu tiên trong tệp cho biết cần đọc bao nhiêu phần tử. */
    if (fscanf(tep, "%d", &n) != 1 || n <= 0) {
        fclose(tep);
        return 0;
    }

    /* Đọc lần lượt n số, in từng số và cộng dồn ngay trong cùng một lượt. */
    printf("Day so doc tu tep:");
    for (i = 0; i < n; ++i) {
        if (fscanf(tep, "%d", &so) != 1) {
            fclose(tep);
            putchar('\n');
            return 0;
        }
        printf(" %d", so);
        tong += so;
    }
    putchar('\n');

    if (fclose(tep) != 0) {
        return 0;
    }
    /* tong là số thực, nên phép chia giữ được phần thập phân. */
    *trungBinh = (double)(tong / n);
    return 1;
}

int main(void)
{
    const char *tenTep = "songuyen.txt";
    int n;
    int *daySo;
    int daGhi;
    double trungBinh;

    /* Nhập n dương và kiểm tra số byte cần cấp phát có biểu diễn được. */
    printf("Nhap so luong so nguyen n: ");
    fflush(stdout);
    if (scanf("%d", &n) != 1 || n <= 0 || (size_t)n > SIZE_MAX / sizeof(*daySo)) {
        fprintf(stderr, "n phai la so nguyen duong va vua bo nho.\n");
        return 1;
    }

    /* Cấp phát đủ chỗ cho n số nguyên rồi đọc dữ liệu từ bàn phím. */
    daySo = malloc((size_t)n * sizeof(*daySo));
    if (daySo == NULL) {
        fprintf(stderr, "Khong du bo nho de luu day so.\n");
        return 1;
    }
    if (!nhapDaySo(daySo, n)) {
        fprintf(stderr, "So nguyen nhap vao khong hop le.\n");
        free(daySo);
        return 1;
    }

    /* Ghi mảng ra tệp và giải phóng vùng nhớ sau khi ghi xong. */
    daGhi = ghiDaySo(tenTep, daySo, n);
    free(daySo);
    if (!daGhi) {
        fprintf(stderr, "Khong ghi duoc tep %s.\n", tenTep);
        return 1;
    }
    /* Đọc lại chính tệp vừa tạo rồi in trung bình cộng. */
    if (!docVaInDaySo(tenTep, &trungBinh)) {
        fprintf(stderr, "Khong doc duoc day so trong tep.\n");
        return 1;
    }
    printf("Trung binh cong: %.10g\n", trungBinh);
    return 0;
}
