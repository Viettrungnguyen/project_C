/*
 * Bài 22 - Phiên bản không tách hàm
 * Liệt kê các số nguyên tố trong khoảng từ 1 đến n.
 */

#include <stdio.h>

int main(void)
{
    int n;
    int soDangXet;
    int uoc;
    int laSoNguyenTo;
    int daTimThay = 0; /* Bằng 1 khi đã in ít nhất một số nguyên tố. */

    /* Nhập n và kiểm tra scanf đã đọc được một số nguyên dương. */
    printf("Nhap n (n >= 1): ");
    if (scanf("%d", &n) != 1 || n < 1) {
        printf("Du lieu khong hop le. n phai la so nguyen duong.\n");
        return 1;
    }

    printf("Cac so nguyen to trong khoang tu 1 den %d la:\n", n);

    /* Bắt đầu từ 2 vì 1 không phải là số nguyên tố. */
    for (soDangXet = 2; soDangXet <= n; ++soDangXet) {
        /* Đặt lại cờ cho mỗi số mới. */
        laSoNguyenTo = 1;

        /* Chỉ thử đến căn bậc hai. Dùng phép chia để tránh tràn khi nhân uoc * uoc. */
        for (uoc = 2; uoc <= soDangXet / uoc; ++uoc) {
            /* Chia hết cho một ước thử thì dừng vòng lặp trong. */
            if (soDangXet % uoc == 0) {
                laSoNguyenTo = 0;
                break;
            }
        }

        /* In số đang xét nếu không tìm được ước nào trong vòng lặp trên. */
        if (laSoNguyenTo) {
            printf("%d ", soDangXet);
            daTimThay = 1;
        }
    }

    /* Với n = 1, vòng lặp không chạy nên chương trình in "Khong co". */
    if (!daTimThay) {
        printf("Khong co");
    }
    printf("\n");

    return 0;
}
