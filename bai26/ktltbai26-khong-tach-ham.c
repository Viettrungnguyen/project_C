/*
 * Bài 26 - Phiên bản không tách hàm
 * Đọc dãy số từ daysonguyen.txt vào mảng động và sắp xếp tăng dần.
 */

#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    const char *tenTep = "daysonguyen.txt";
    FILE *tep;
    int *a = NULL;
    int n;
    int i;
    int j;
    int viTriNhoNhat;
    int tam;

    /* Mở tệp ở chế độ đọc. */
    tep = fopen(tenTep, "r");
    if (tep == NULL) {
        printf("Khong the mo tep %s.\n", tenTep);
        return 1;
    }

    /* Số nguyên đầu tiên trong tệp là số lượng phần tử n. */
    if (fscanf(tep, "%d", &n) != 1 || n <= 0) {
        printf("So luong phan tu trong tep khong hop le.\n");
        fclose(tep);
        return 1;
    }

    /* Cấp phát bộ nhớ cho n số nguyên và kiểm tra kết quả. */
    a = (int *)malloc((size_t)n * sizeof(int));
    if (a == NULL) {
        printf("Khong du bo nho de tao mang.\n");
        fclose(tep);
        return 1;
    }

    /* Đọc từng số vào mảng rồi đóng tệp khi đọc xong. */
    for (i = 0; i < n; ++i) {
        if (fscanf(tep, "%d", &a[i]) != 1) {
            printf("Tep khong chua du %d so nguyen.\n", n);
            free(a);
            fclose(tep);
            return 1;
        }
    }
    fclose(tep);

    /* In dãy theo thứ tự đọc từ tệp. */
    printf("Day so ban dau: ");
    for (i = 0; i < n; ++i) {
        printf("%d", a[i]);
        if (i < n - 1) {
            printf(" ");
        }
    }
    printf("\n");

    /* Sắp xếp chọn. Mỗi lượt đưa số nhỏ nhất của đoạn chưa xếp về vị trí i.
       Sau khi xếp xong các vị trí trước đó, phần tử cuối tự ở đúng chỗ. */
    for (i = 0; i < n - 1; ++i) {
        viTriNhoNhat = i;

        /* Quét phần còn lại để tìm chỉ số của phần tử nhỏ nhất. */
        for (j = i + 1; j < n; ++j) {
            if (a[j] < a[viTriNhoNhat]) {
                viTriNhoNhat = j;
            }
        }

        /* Nếu cần đổi chỗ, dùng tam để giữ giá trị cũ của a[i]. */
        if (viTriNhoNhat != i) {
            tam = a[i];
            a[i] = a[viTriNhoNhat];
            a[viTriNhoNhat] = tam;
        }
    }

    /* In dãy đã sắp xếp. */
    printf("Day so sau khi sap xep tang dan: ");
    for (i = 0; i < n; ++i) {
        printf("%d", a[i]);
        if (i < n - 1) {
            printf(" ");
        }
    }
    printf("\n");

    /* Giải phóng mảng động sau khi dùng xong. */
    free(a);
    return 0;
}
