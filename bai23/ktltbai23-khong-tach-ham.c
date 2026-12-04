/*
 * Bài 23 - Phiên bản không tách hàm
 * Đọc dãy từ daysonguyen.txt, xóa mọi phần tử bằng x
 * và thay mảng cũ bằng mảng mới có đúng số phần tử còn lại.
 */

#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    const char *tenTep = "daysonguyen.txt";
    FILE *tep;
    int *a = NULL;
    int *mangMoi = NULL;
    int n;
    int x;
    int soPhanTuConLai = 0;
    int i;
    int j = 0; /* Vị trí tiếp theo cần ghi trong mảng mới. */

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

    /* Đọc từng số vào đúng vị trí rồi đóng tệp khi đọc xong. */
    for (i = 0; i < n; ++i) {
        if (fscanf(tep, "%d", &a[i]) != 1) {
            printf("Tep khong chua du %d so nguyen.\n", n);
            free(a);
            fclose(tep);
            return 1;
        }
    }
    fclose(tep);

    /* In dãy gốc để đối chiếu với kết quả sau khi xóa. */
    printf("Day so ban dau (%d phan tu): ", n);
    for (i = 0; i < n; ++i) {
        printf("%d", a[i]);
        if (i < n - 1) {
            printf(" ");
        }
    }

    /* Nhập giá trị cần xóa và giải phóng mảng nếu nhập lỗi. */
    printf("\nNhap gia tri x can xoa: ");
    if (scanf("%d", &x) != 1) {
        printf("Gia tri x khong hop le.\n");
        free(a);
        return 1;
    }

    /* Đếm số phần tử khác x để biết mảng mới cần bao nhiêu ô. */
    for (i = 0; i < n; ++i) {
        if (a[i] != x) {
            ++soPhanTuConLai;
        }
    }

    /* Nếu xóa hết, mangMoi giữ giá trị NULL và không cần cấp phát. */
    if (soPhanTuConLai > 0) {
        mangMoi = (int *)malloc((size_t)soPhanTuConLai * sizeof(int));
        if (mangMoi == NULL) {
            printf("Khong du bo nho de thay doi kich thuoc mang.\n");
            free(a);
            return 1;
        }

        /* Duyệt theo thứ tự cũ. Chỉ tăng j khi chép một phần tử được giữ lại. */
        for (i = 0; i < n; ++i) {
            if (a[i] != x) {
                mangMoi[j] = a[i];
                ++j;
            }
        }
    }

    /* Giải phóng mảng cũ rồi cập nhật con trỏ a và độ dài n. */
    free(a);
    a = mangMoi;
    n = soPhanTuConLai;

    /* In dãy còn lại. Nếu n bằng 0, in thông báo mảng rỗng. */
    printf("Day so sau khi xoa tat ca phan tu bang %d (%d phan tu): ", x, n);
    if (n == 0) {
        printf("(rong)");
    } else {
        for (i = 0; i < n; ++i) {
            printf("%d", a[i]);
            if (i < n - 1) {
                printf(" ");
            }
        }
    }
    printf("\n");

    /* Giải phóng mảng kết quả. Gọi free(NULL) cũng hợp lệ. */
    free(a);
    return 0;
}
