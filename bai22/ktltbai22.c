/*
 * BÀI 22 - LIỆT KÊ CÁC SỐ NGUYÊN TỐ TỪ 1 ĐẾN n
 *
 * Hướng dẫn:
 * 1. Biên dịch: gcc ktltbai22.c -o ktltbai22
 * 2. Chạy chương trình và nhập một số nguyên dương n.
 * 3. Chương trình gọi hàm laSoNguyenTo() để kiểm tra từng số
 *    trong đoạn từ 2 đến n, sau đó in các số nguyên tố tìm được.
 *
 * Lưu ý: Số nguyên tố là số nguyên lớn hơn 1, chỉ chia hết cho 1
 * và chính nó.
 */

#include <stdio.h>

/* Trả về 1 nếu n là số nguyên tố, ngược lại trả về 0. */
int laSoNguyenTo(int n)
{
    int i;

    if (n < 2) {
        return 0;
    }

    /* Chỉ cần thử các ước từ 2 đến căn bậc hai của n.
       Viết i <= n / i để tránh tràn số khi tính i * i. */
    for (i = 2; i <= n / i; ++i) {
        if (n % i == 0) {
            return 0;
        }
    }

    return 1;
}

int main(void)
{
    int n;
    int i;
    int daTimThay = 0;

    printf("Nhap n (n >= 1): ");
    if (scanf("%d", &n) != 1 || n < 1) {
        printf("Du lieu khong hop le. n phai la so nguyen duong.\n");
        return 1;
    }

    printf("Cac so nguyen to trong khoang tu 1 den %d la:\n", n);
    for (i = 2; i <= n; ++i) {
        if (laSoNguyenTo(i)) {
            printf("%d ", i);
            daTimThay = 1;
        }
    }

    if (!daTimThay) {
        printf("Khong co");
    }
    printf("\n");

    return 0;
}
