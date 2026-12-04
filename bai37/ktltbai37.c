/* Bài 37. Thay phần tử thứ k trong tệp nhị phân songuyen.dat. */
#include <stdio.h>

/* Đếm số phần tử dựa vào kích thước tệp. Trả về -1 khi có lỗi. */
long demSoNguyen(FILE *tep)
{
    long kichThuoc;
    const long kichThuocSo = (long)sizeof(int);

    /* Đưa vị trí đọc ghi đến cuối tệp để lấy tổng số byte bằng ftell. */
    if (fseek(tep, 0, SEEK_END) != 0) {
        return -1;
    }
    kichThuoc = ftell(tep);
    /* Tệp gồm các int liên tiếp, nên kích thước phải chia hết cho sizeof(int). */
    if (kichThuoc < 0 || kichThuoc % kichThuocSo != 0) {
        return -1;
    }
    return kichThuoc / kichThuocSo;
}

/* Ghi đè đúng một số nguyên tại vị trí k đã được kiểm tra. */
int thayPhanTu(FILE *tep, long k, int x)
{
    /* k bắt đầu từ 1, nên có k - 1 phần tử nằm trước vị trí cần ghi. */
    long viTri = (k - 1) * (long)sizeof(x);

    /* Chỉ ghi sau khi đã di chuyển thành công tới byte tính từ đầu tệp. */
    return fseek(tep, viTri, SEEK_SET) == 0 && fwrite(&x, sizeof(x), 1, tep) == 1;
}

int main(void)
{
    const char *tenTep = "songuyen.dat";
    /* rb+ mở tệp nhị phân có sẵn để vừa đọc vừa ghi. */
    FILE *tep = fopen(tenTep, "rb+");
    long n, k;
    int x, daGhi;

    if (tep == NULL) {
        fprintf(stderr, "Khong mo duoc tep %s.\n", tenTep);
        return 1;
    }

    /* Xác định số phần tử để giới hạn vị trí người dùng được chọn. */
    n = demSoNguyen(tep);
    if (n <= 0) {
        fprintf(stderr, "Tep rong hoac khong chua day so nguyen hop le.\n");
        fclose(tep);
        return 1;
    }

    /* Nhập vị trí k theo cách đếm từ 1 và kiểm tra k thuộc đoạn [1, n]. */
    printf("Nhap vi tri k (1 den %ld): ", n);
    fflush(stdout);
    if (scanf("%ld", &k) != 1 || k < 1 || k > n) {
        fprintf(stderr, "k phai nam trong khoang 1 den %ld.\n", n);
        fclose(tep);
        return 1;
    }

    /* Đọc giá trị mới trước khi thay đổi dữ liệu trong tệp. */
    printf("Nhap so nguyen x: ");
    fflush(stdout);
    if (scanf("%d", &x) != 1) {
        fprintf(stderr, "x phai la so nguyen.\n");
        fclose(tep);
        return 1;
    }

    /* Ghi đè phần tử và kiểm tra cả lỗi ghi có thể xuất hiện khi đóng tệp. */
    daGhi = thayPhanTu(tep, k, x);
    if (fclose(tep) != 0 || !daGhi) {
        fprintf(stderr, "Khong cap nhat duoc tep %s.\n", tenTep);
        return 1;
    }
    printf("Da thay phan tu thu %ld bang %d.\n", k, x);
    return 0;
}
