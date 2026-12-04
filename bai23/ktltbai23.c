/*
 * BÀI 23 - XÓA CÁC PHẦN TỬ CÓ GIÁ TRỊ BẰNG x TRONG MẢNG ĐỘNG
 *
 * Hướng dẫn:
 * 1. Tạo tệp daysonguyen.txt theo định dạng:
 *       Dòng đầu: số lượng phần tử n.
 *       Phần còn lại: n số nguyên, cách nhau bởi khoảng trắng/xuống dòng.
 * 2. Biên dịch: gcc ktltbai23.c -o ktltbai23
 * 3. Đặt daysonguyen.txt cùng thư mục với chương trình, chạy chương
 *    trình và nhập giá trị x cần xóa.
 * 4. Hàm xoaGiaTri() tạo mảng mới có đúng kích thước còn lại, sao chép
 *    các phần tử khác x sang mảng mới và giải phóng mảng cũ.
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

/* In các phần tử của dãy số trên một dòng. */
void xuatDaySo(const int *a, int n)
{
    int i;

    if (n == 0) {
        printf("(rong)");
        return;
    }

    for (i = 0; i < n; ++i) {
        printf("%d", a[i]);
        if (i < n - 1) {
            printf(" ");
        }
    }
}

/* Xóa tất cả phần tử bằng x và thay mảng cũ bằng mảng mới
   có đúng số phần tử còn lại. */
int xoaGiaTri(int **a, int *n, int x)
{
    int soPhanTuConLai = 0;
    int *mangMoi = NULL;
    int i;
    int j = 0;

    /* Đếm trước để biết chính xác kích thước mảng mới. */
    for (i = 0; i < *n; ++i) {
        if ((*a)[i] != x) {
            ++soPhanTuConLai;
        }
    }

    if (soPhanTuConLai > 0) {
        mangMoi = (int *)malloc((size_t)soPhanTuConLai * sizeof(int));
        if (mangMoi == NULL) {
            return 0;
        }

        for (i = 0; i < *n; ++i) {
            if ((*a)[i] != x) {
                mangMoi[j++] = (*a)[i];
            }
        }
    }

    free(*a);
    *a = mangMoi;
    *n = soPhanTuConLai;
    return 1;
}

int main(void)
{
    const char *tenTep = "daysonguyen.txt";
    int *a = NULL;
    int n = 0;
    int x;

    if (!docDaySo(tenTep, &a, &n)) {
        printf("Khong the doc tep %s. Hay kiem tra dinh dang tep.\n", tenTep);
        return 1;
    }

    printf("Day so ban dau (%d phan tu): ", n);
    xuatDaySo(a, n);
    printf("\nNhap gia tri x can xoa: ");

    if (scanf("%d", &x) != 1) {
        printf("Gia tri x khong hop le.\n");
        free(a);
        return 1;
    }

    if (!xoaGiaTri(&a, &n, x)) {
        printf("Khong du bo nho de thay doi kich thuoc mang.\n");
        free(a);
        return 1;
    }

    printf("Day so sau khi xoa tat ca phan tu bang %d (%d phan tu): ", x, n);
    xuatDaySo(a, n);
    printf("\n");

    free(a);
    return 0;
}
