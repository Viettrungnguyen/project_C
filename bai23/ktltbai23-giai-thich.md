# Bài 23 · Xóa mọi phần tử bằng x trong mảng động

Mở [ktltbai23.c](ktltbai23.c) và đối chiếu cột **Dòng** với số dòng trong trình soạn thảo. Các dòng trống dùng để tách các đoạn cho dễ đọc. Chương trình đọc [daysonguyen.txt](daysonguyen.txt) từ thư mục làm việc hiện tại. Số đầu tiên là số lượng phần tử, sau đó là các giá trị trong dãy.

## Vì sao truyền `&a` cho tham số `int **a`?

Trong `main`, `int *a = NULL;` tạo một **biến con trỏ**. Ô nhớ của biến `a` sẽ chứa địa chỉ phần tử đầu của mảng sau khi đọc tệp. Bản thân ô nhớ của biến `a` cũng có địa chỉ riêng.

| Biểu thức ở nơi gọi | Kiểu | Ý nghĩa |
| --- | --- | --- |
| `n` | `int` | Số lượng phần tử hiện tại. |
| `&n` | `int *` | Địa chỉ ô `n`. Hàm có thể ghi số lượng mới vào ô đó. |
| `a` | `int *` | Địa chỉ đầu mảng hiện tại, hoặc `NULL` trước khi đọc. |
| `&a` | `int **` | Địa chỉ **ô biến con trỏ** `a`. Hàm có thể ghi địa chỉ mảng mới vào ô đó. |
| `a[i]` | `int` | Phần tử thứ `i` trong mảng, tính từ 0. |
| `&a[i]` | `int *` | Địa chỉ của chính phần tử thứ `i`, khi phần tử đó tồn tại. |

Ở lời gọi `docDaySo(tenTep, &a, &n)`, C sao chép **giá trị địa chỉ** `&a` vào tham số `int **a` và sao chép `&n` vào tham số `int *n`. Hai biến có tên `a` trong `main` và trong hàm là hai biến riêng. Chúng liên kết với nhau qua địa chỉ.

```text
tham số a trong hàm (int **) ──► ô a trong main (int *) ──► phần tử đầu (int)
tham số n trong hàm (int *)  ──► ô n trong main (int)
```

Trong hàm, `*a` chỉ chính ô con trỏ của `main`. Khi thực hiện `*a = mang;`, hàm đặt địa chỉ đầu mảng vừa cấp phát vào ô đó. Nếu chỉ truyền `a` cho tham số `int *p` rồi gán `p = mang;`, phép gán sẽ đổi bản sao địa chỉ trong `p` và `a` của `main` vẫn giữ giá trị cũ. Khi hai con trỏ cùng trỏ vào một mảng hợp lệ, viết `p[i] = 7;` vẫn sửa được phần tử của mảng chung.

- Trong **khai báo** `int **a`, hai dấu `*` mô tả kiểu con trỏ tới con trỏ kiểu `int`.
- Trong **biểu thức** `*a`, dấu `*` truy cập ô mà tham số đang trỏ tới.
- `(*a)[i]` lấy địa chỉ đầu mảng từ ô `*a` rồi truy cập phần tử thứ `i`. Cặp ngoặc buộc lấy `*a` trước khi áp dụng chỉ số. Cú pháp `*a[i]` sẽ được hiểu thành `*(a[i])` vì `[]` có độ ưu tiên cao hơn.
- `**a` trong biểu thức cho giá trị phần tử đầu khi mảng hợp lệ và có ít nhất một phần tử. Với `*a == NULL`, chương trình chỉ có thể đọc ô con trỏ `*a`, chưa thể đọc phần tử.

Ví dụ nhỏ dưới đây dùng một biến `int` có sẵn để tập trung vào cách đổi địa chỉ trong con trỏ.

```c
void doiDiaChi(int **p, int *diaChiMoi)
{
    *p = diaChiMoi;  /* Đổi giá trị trong ô con trỏ mà p trỏ tới. */
}

int main(void)
{
    int cu = 3;
    int moi = 7;
    int *a = &cu;            /* a đang trỏ tới cu, nên *a bằng 3. */
    doiDiaChi(&a, &moi);     /* Sau lời gọi, a trỏ tới moi, nên *a bằng 7. */
    return 0;
}
```

Khi gọi hàm, `p` nhận địa chỉ `&a` và `diaChiMoi` nhận địa chỉ `&moi`. Dòng `*p = diaChiMoi;` có tác dụng giống như viết `a = &moi;` ngay trong `main`. Trong bài 23, địa chỉ cần ghi là địa chỉ do `malloc` cấp phát.

## Đọc tệp · `docDaySo`

| Dòng | Mã C | Giải thích |
| --- | --- | --- |
| 1–13 | `/* ... */` | Chú thích ghi định dạng tệp, cách chạy và ý tưởng tạo mảng mới. |
| 15 | `#include <stdio.h>` | Khai báo `FILE`, `fopen`, `fscanf`, `fclose`, `printf` và `scanf`. |
| 16 | `#include <stdlib.h>` | Khai báo `malloc` và `free` để quản lý bộ nhớ động. |
| 18–19 | `/* Đọc dãy số ... */` | Ghi quy ước trả về `1` khi thành công và `0` khi lỗi. |
| 20 | `int docDaySo(const char *tenTep, int **a, int *n)` | `const char *tenTep` trỏ tới chuỗi tên tệp, được dùng để đọc ký tự. Hai tham số còn lại nhận địa chỉ để ghi ra mảng và số lượng. `int` đầu tiên là kiểu mã kết quả. |
| 21 | `{` | Mở thân hàm đọc tệp. |
| 22 | `FILE *tep;` | Khai báo con trỏ dùng để làm việc với luồng tệp do thư viện C mở. |
| 23 | `int *mang;` | Biến cục bộ sẽ giữ địa chỉ vùng nhớ mới cấp phát. |
| 24 | `int i;` | Biến chỉ số để đọc từng phần tử. |
| 26 | `tep = fopen(tenTep, "r");` | Mở tệp ở chế độ đọc và lưu kết quả vào `tep`. |
| 27 | `if (tep == NULL) {` | Kiểm tra xem có mở tệp được không. |
| 28 | `return 0;` | Báo lỗi mở tệp. |
| 29 | `}` | Đóng khối xử lý lỗi mở tệp. |
| 31 | `if (fscanf(tep, "%d", n) != 1 \|\| *n <= 0) {` | Đọc số đầu tiên và ghi vào ô do `n` trỏ tới. Trong hàm, `n` đã là `int *` nên truyền thẳng `n` cho `%d`. `&n` lúc này có kiểu `int **`. Nếu đọc thành công, kiểm tra giá trị `*n` phải dương. |
| 32 | `fclose(tep);` | Đóng tệp đã mở khi dòng số lượng không hợp lệ. |
| 33 | `return 0;` | Báo lỗi đọc số lượng. |
| 34 | `}` | Đóng khối kiểm tra số lượng. |
| 36 | `mang = (int *)malloc((size_t)(*n) * sizeof(int));` | Tính số byte bằng số phần tử nhân với kích thước một `int`. `size_t` là kiểu dùng cho kích thước bộ nhớ. `malloc` cấp phát vùng nhớ chưa khởi tạo. Mã ép kết quả `void *` sang `int *`, phép ép này có thể lược bỏ trong C. |
| 37 | `if (mang == NULL) {` | Kiểm tra xem cấp phát có thất bại không. |
| 38 | `fclose(tep);` | Đóng tệp khi cấp phát thất bại. |
| 39 | `return 0;` | Báo lỗi cấp phát. |
| 40 | `}` | Đóng khối xử lý lỗi cấp phát. |
| 42 | `for (i = 0; i < *n; ++i) {` | Duyệt đủ các chỉ số từ 0 đến `*n - 1`. |
| 43 | `if (fscanf(tep, "%d", &mang[i]) != 1) {` | Đưa địa chỉ của ô thứ `i` cho `fscanf`. Nếu đọc được một số, hàm ghi trực tiếp vào ô đó. Trả về khác 1 nghĩa là chưa gán được số, chẳng hạn khi hết tệp. |
| 44 | `free(mang);` | Giải phóng mảng đã cấp phát vì không đọc đủ dữ liệu hợp lệ. |
| 45 | `fclose(tep);` | Đóng tệp trước khi rời hàm. |
| 46 | `return 0;` | Báo lỗi đọc phần tử. |
| 47 | `}` | Đóng khối xử lý lỗi đọc phần tử. |
| 48 | `}` | Đóng vòng lặp đọc các phần tử. |
| 50 | `fclose(tep);` | Đóng tệp sau khi đọc đủ dãy, tách việc sử dụng mảng khỏi luồng tệp. |
| 51 | `*a = mang;` | Ghi địa chỉ đầu mảng vào biến `a` của `main`. Biến cục bộ `mang` hết phạm vi khi hàm kết thúc nhưng vùng nhớ cấp phát vẫn tồn tại đến khi được `free`. |
| 52 | `return 1;` | Báo đã đọc thành công. |
| 53 | `}` | Đóng thân hàm. |

## In dãy · `xuatDaySo`

| Dòng | Mã C | Giải thích |
| --- | --- | --- |
| 55 | `/* In các phần tử ... */` | Giới thiệu chức năng in dãy. |
| 56 | `void xuatDaySo(const int *a, int n)` | Nhận bản sao địa chỉ đầu mảng và bản sao số lượng. `const int *a` cho phép đọc các phần tử qua `a`. Hàm trả về kiểu `void`, tức không trả giá trị. |
| 57 | `{` | Mở thân hàm in. |
| 58 | `int i;` | Khai báo chỉ số phần tử đang in. |
| 60 | `if (n == 0) {` | Kiểm tra dãy rỗng, chẳng hạn sau khi xóa hết phần tử. |
| 61 | `printf("(rong)");` | In thông báo biểu thị dãy rỗng. |
| 62 | `return;` | Kết thúc hàm `void` mà không đọc phần tử nào. |
| 63 | `}` | Đóng khối xử lý dãy rỗng. |
| 65 | `for (i = 0; i < n; ++i) {` | Duyệt lần lượt các chỉ số hợp lệ. |
| 66 | `printf("%d", a[i]);` | In giá trị số nguyên ở vị trí `i`. |
| 67 | `if (i < n - 1) {` | Kiểm tra còn phần tử tiếp theo không. |
| 68 | `printf(" ");` | In dấu cách giữa hai phần tử. |
| 69 | `}` | Đóng khối in dấu cách. |
| 70 | `}` | Đóng vòng lặp in dãy. |
| 71 | `}` | Đóng hàm. Hàm để nơi gọi quyết định khi nào xuống dòng. |

## Xóa và đổi kích thước · `xoaGiaTri`

| Dòng | Mã C | Giải thích |
| --- | --- | --- |
| 73–74 | `/* Xóa tất cả ... */` | Mô tả kết quả cần đạt sau khi xóa. |
| 75 | `int xoaGiaTri(int **a, int *n, int x)` | Nhận địa chỉ hai biến của `main` để cập nhật địa chỉ mảng và số lượng. `x` được truyền theo giá trị vì chỉ dùng để so sánh. |
| 76 | `{` | Mở thân hàm xóa. |
| 77 | `int soPhanTuConLai = 0;` | Khởi tạo bộ đếm số phần tử sẽ giữ. |
| 78 | `int *mangMoi = NULL;` | Khởi tạo địa chỉ mảng mới ở trạng thái chưa cấp phát. |
| 79 | `int i;` | Chỉ số đọc từ mảng cũ. |
| 80 | `int j = 0;` | Chỉ số của ô tiếp theo sẽ ghi vào mảng mới. |
| 82 | `/* Đếm trước ... */` | Giải thích vì sao phải duyệt một lượt để biết kích thước cần cấp phát. |
| 83 | `for (i = 0; i < *n; ++i) {` | Duyệt toàn bộ mảng cũ để đếm. |
| 84 | `if ((*a)[i] != x) {` | Lấy phần tử thứ `i` từ mảng cũ và kiểm tra nó có khác `x` không. |
| 85 | `++soPhanTuConLai;` | Tăng bộ đếm nếu phần tử được giữ. |
| 86 | `}` | Đóng khối tăng bộ đếm. |
| 87 | `}` | Đóng vòng lặp đếm. |
| 89 | `if (soPhanTuConLai > 0) {` | Chỉ cấp phát vùng nhớ và sao chép khi có ít nhất một phần tử cần giữ. |
| 90 | `mangMoi = (int *)malloc((size_t)soPhanTuConLai * sizeof(int));` | Cấp phát đúng số byte cần cho các phần tử giữ lại. |
| 91 | `if (mangMoi == NULL) {` | Kiểm tra kết quả cấp phát. |
| 92 | `return 0;` | Báo lỗi. Thời điểm này mảng cũ vẫn hợp lệ, để `main` giải phóng ở dòng 132. |
| 93 | `}` | Đóng khối xử lý lỗi cấp phát. |
| 95 | `for (i = 0; i < *n; ++i) {` | Duyệt lại mảng cũ để chép các phần tử được giữ. |
| 96 | `if ((*a)[i] != x) {` | Bỏ qua từng phần tử có giá trị bằng `x`. |
| 97 | `mangMoi[j++] = (*a)[i];` | Giá trị cũ của `j` chọn ô đích, sau đó `j` tăng thêm 1. Có thể đọc như hai câu lệnh `mangMoi[j] = (*a)[i];` và `++j;`. Chỉ tăng `j` khi chép, nên mảng mới liền mạch và giữ thứ tự ban đầu. |
| 98 | `}` | Đóng khối chép một phần tử. |
| 99 | `}` | Đóng vòng lặp chép. |
| 100 | `}` | Đóng khối xử lý khi còn phần tử. |
| 102 | `free(*a);` | Giải phóng vùng nhớ cũ sau khi chép xong. `*a` là địa chỉ đầu vùng cấp phát. `a` là địa chỉ của biến con trỏ trong `main`. |
| 103 | `*a = mangMoi;` | Ghi địa chỉ mảng mới vào biến `a` của `main`. Nếu xóa hết, địa chỉ mới là `NULL`. |
| 104 | `*n = soPhanTuConLai;` | Cập nhật biến số lượng của `main`. |
| 105 | `return 1;` | Báo đã hoàn tất việc xóa. |
| 106 | `}` | Đóng thân hàm. |

## Điều phối chương trình · `main`

| Dòng | Mã C | Giải thích |
| --- | --- | --- |
| 108 | `int main(void)` | Điểm bắt đầu của chương trình. `void` trong ngoặc chỉ rằng hàm không nhận tham số. |
| 109 | `{` | Mở thân hàm `main`. |
| 110 | `const char *tenTep = "daysonguyen.txt";` | Giữ địa chỉ chuỗi tên tệp để dùng khi mở tệp và báo lỗi. |
| 111 | `int *a = NULL;` | Tạo biến lưu địa chỉ mảng. Ban đầu biến chưa trỏ tới mảng nào. |
| 112 | `int n = 0;` | Khởi tạo biến lưu độ dài mảng. |
| 113 | `int x;` | Khai báo ô số nguyên dùng để nhận giá trị cần xóa. |
| 115 | `if (!docDaySo(tenTep, &a, &n)) {` | Truyền tên tệp và địa chỉ của hai biến cần cập nhật. Dấu `!` làm khối lỗi chạy khi hàm trả về `0`. |
| 116 | `printf("Khong the doc tep %s. ...\n", tenTep);` | In lỗi và thay `%s` bằng chuỗi tên tệp. `\n` xuống dòng. |
| 117 | `return 1;` | Thoát chương trình với mã lỗi. |
| 118 | `}` | Đóng khối xử lý lỗi đọc tệp. |
| 120 | `printf("Day so ban dau (%d phan tu): ", n);` | In tiêu đề và thay `%d` bằng độ dài hiện tại. |
| 121 | `xuatDaySo(a, n);` | Truyền địa chỉ đầu mảng và số lượng để in dãy ban đầu. |
| 122 | `printf("\nNhap gia tri x can xoa: ");` | Xuống dòng rồi nhắc nhập `x`. |
| 124 | `if (scanf("%d", &x) != 1) {` | Truyền địa chỉ ô `x` để `scanf` có thể ghi số vào đó. Đi vào khối lỗi nếu chưa gán được một số. |
| 125 | `printf("Gia tri x khong hop le.\n");` | In lỗi nhập `x`. |
| 126 | `free(a);` | Giải phóng mảng đã đọc trước khi thoát. |
| 127 | `return 1;` | Thoát chương trình với mã lỗi. |
| 128 | `}` | Đóng khối xử lý lỗi nhập. |
| 130 | `if (!xoaGiaTri(&a, &n, x)) {` | Đưa `&a` và `&n` để hàm cập nhật hai biến. Đưa trực tiếp giá trị `x` vì hàm chỉ đọc nó. |
| 131 | `printf("Khong du bo nho ...\n");` | Báo không cấp phát được mảng mới. |
| 132 | `free(a);` | Giải phóng mảng cũ vẫn thuộc về `main` khi thao tác xóa thất bại. |
| 133 | `return 1;` | Thoát chương trình với mã lỗi. |
| 134 | `}` | Đóng khối xử lý lỗi xóa. |
| 136 | `printf("Day so sau khi xoa ... %d (%d phan tu): ", x, n);` | Hai `%d` lần lượt in giá trị đã xóa và số phần tử còn lại. |
| 137 | `xuatDaySo(a, n);` | In mảng mới với số lượng đã cập nhật. |
| 138 | `printf("\n");` | Xuống dòng sau khi in kết quả. |
| 140 | `free(a);` | Giải phóng mảng mới. Nếu xóa hết, `a == NULL` và `free(NULL)` hợp lệ, không thực hiện thao tác nào. |
| 141 | `return 0;` | Báo chương trình kết thúc thành công. |
| 142 | `}` | Đóng thân hàm `main`. |

## Ví dụ chạy tay với `x = 3`

Với tệp mẫu, sau khi đọc, `a` trong `main` trỏ tới mảng `[7, 3, 9, 3, -2, 8, 3, 1, 10, 5]` và `n = 10`. Hàm xóa đếm được 7 phần tử khác `3`, cấp phát một mảng 7 ô rồi chép `[7, 9, -2, 8, 1, 10, 5]`. Sau khi giải phóng mảng cũ, hai phép gán `*a = mangMoi;` và `*n = soPhanTuConLai;` làm `main` nhận địa chỉ mảng mới và `n = 7`.

Nếu tệp chứa ba số `3 3 3` và vẫn nhập `x = 3`, bộ đếm bằng 0. Hàm giải phóng mảng cũ và đặt `a = NULL`, `n = 0` trong `main`. Khi in, chương trình hiện `(rong)`.
