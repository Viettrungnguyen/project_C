/* Bài 35. Dán mã vào Programiz C, bấm Run rồi nhập n và n số nguyên.
   Ví dụ nhập 4 2 -3 7 4. */
#include <stdio.h>

/* Nhập n, sau đó ghi từng số vừa nhập vào tệp văn bản. */
int nhapVaGhiDaySo(const char *tenTep)
{
    FILE *tep;
    int n, so, i;

    /* Kiểm tra n trước khi mở tệp để ghi. */
    printf("Nhap so luong so nguyen n: ");
    fflush(stdout);
    if (scanf("%d", &n) != 1 || n <= 0) {
        return 0;
    }

    tep = fopen(tenTep, "w");
    if (tep == NULL) {
        return 0;
    }

    /* Dòng đầu của tệp chỉ chứa số lượng phần tử. */
    if (fprintf(tep, "%d\n", n) < 0) {
        fclose(tep);
        return 0;
    }

    /* Sau mỗi số ghi một dấu cách. Sau số cuối thì xuống dòng. */
    for (i = 0; i < n; ++i) {
        printf("Nhap so nguyen thu %d: ", i + 1);
        fflush(stdout);
        if (scanf("%d", &so) != 1) {
            fclose(tep);
            return 0;
        }
        if (fprintf(tep, "%d%c", so, i == n - 1 ? '\n' : ' ') < 0) {
            fclose(tep);
            return 0;
        }
    }

    /* Kiểm tra kết quả đóng tệp sau khi ghi đủ n số. */
    return fclose(tep) == 0;
}

/* Mở lại tệp, in từng số và tính trung bình cộng. */
int docVaTinhTrungBinh(const char *tenTep)
{
    FILE *tep = fopen(tenTep, "r");
    int n, so, i;
    long long tong = 0;

    if (tep == NULL) {
        return 0;
    }

    /* Đọc n từ dòng đầu để biết cần đọc bao nhiêu số. */
    if (fscanf(tep, "%d", &n) != 1 || n <= 0) {
        fclose(tep);
        return 0;
    }

    /* In và cộng dồn từng số ngay sau khi đọc. */
    printf("Day so doc tu tep:");
    for (i = 0; i < n; ++i) {
        if (fscanf(tep, "%d", &so) != 1) {
            putchar('\n');
            fclose(tep);
            return 0;
        }
        printf(" %d", so);
        tong += so;
    }
    putchar('\n');

    if (fclose(tep) != 0) {
        return 0;
    }

    /* Đổi tổng sang double để phép chia giữ phần thập phân. */
    printf("Trung binh cong: %.10g\n", (double)tong / n);
    return 1;
}

int main(void)
{
    const char *tenTep = "songuyen.txt";

    /* Ghi tệp trước rồi mở lại để đọc và tính kết quả. */
    if (!nhapVaGhiDaySo(tenTep)) {
        fprintf(stderr, "Loi khi nhap du lieu hoac ghi tep.\n");
        return 1;
    }
    if (!docVaTinhTrungBinh(tenTep)) {
        fprintf(stderr, "Khong doc duoc day so trong tep.\n");
        return 1;
    }
    return 0;
}
