/*
 * BÀI 26 - SẮP XẾP DÃY SỐ NGUYÊN TĂNG DẦN
 *
 * Hướng dẫn:
 * 1. Tạo tệp daysonguyen.txt theo định dạng:
 *       Dòng đầu: số lượng phần tử n.
 *       Phần còn lại: n số nguyên, cách nhau bởi khoảng trắng/xuống dòng.
 * 2. Biên dịch: gcc ktltbai26.c -o ktltbai26
 * 3. Đặt daysonguyen.txt cùng thư mục với chương trình và chạy.
 * 4. Chương trình đọc dãy số vào mảng động, gọi hàm sapXepTangDan(),
 *    dùng hàm hoanDoi() khi cần đổi chỗ, rồi gọi xuatDaySo().
 */

#include <stdio.h>
#include <stdlib.h>

/* Đọc dãy số từ tệp vào mảng động.
   Trả về 1 nếu thành công, ngược lại trả về 0. */
int docDaySo(const char *tenTep, int **a, int *n)
{
    FILE *tep;
    int *mang;
    int i;

    tep = fopen(tenTep, "r");
    if (tep == NULL) {
        return 0;
    }

    if (fscanf(tep, "%d", n) != 1 || *n <= 0) {
        fclose(tep);
        return 0;
    }

    mang = (int *)malloc((size_t)(*n) * sizeof(int));
    if (mang == NULL) {
        fclose(tep);
        return 0;
    }

    for (i = 0; i < *n; ++i) {
        if (fscanf(tep, "%d", &mang[i]) != 1) {
            free(mang);
            fclose(tep);
            return 0;
        }
    }

    fclose(tep);
    *a = mang;
    return 1;
}

/* Hoán đổi nội dung của hai ô nhớ số nguyên. */
void hoanDoi(int *x, int *y)
{
    int tam = *x;
    *x = *y;
    *y = tam;
}

/* Sắp xếp chọn: tại mỗi vị trí i, tìm phần tử nhỏ nhất
   trong đoạn còn lại và đưa nó về vị trí i. */
void sapXepTangDan(int *a, int n)
{
    int i;
    int j;
    int viTriNhoNhat;

    for (i = 0; i < n - 1; ++i) {
        viTriNhoNhat = i;

        for (j = i + 1; j < n; ++j) {
            if (a[j] < a[viTriNhoNhat]) {
                viTriNhoNhat = j;
            }
        }

        if (viTriNhoNhat != i) {
            hoanDoi(&a[i], &a[viTriNhoNhat]);
        }
    }
}

/* Đưa dãy số ra màn hình trên một dòng. */
void xuatDaySo(const int *a, int n)
{
    int i;

    for (i = 0; i < n; ++i) {
        printf("%d", a[i]);
        if (i < n - 1) {
            printf(" ");
        }
    }
    printf("\n");
}

int main(void)
{
    const char *tenTep = "daysonguyen.txt";
    int *a = NULL;
    int n = 0;

    if (!docDaySo(tenTep, &a, &n)) {
        printf("Khong the doc tep %s. Hay kiem tra dinh dang tep.\n", tenTep);
        return 1;
    }

    printf("Day so ban dau: ");
    xuatDaySo(a, n);

    sapXepTangDan(a, n);

    printf("Day so sau khi sap xep tang dan: ");
    xuatDaySo(a, n);

    free(a);
    return 0;
}
