# Bài 26 · Sắp xếp dãy số tăng dần

Mở [ktltbai26.c](ktltbai26.c) và đối chiếu cột **Dòng** với số dòng trong trình soạn thảo. Các dòng trống dùng để tách các đoạn cho dễ đọc. Chương trình đọc [daysonguyen.txt](daysonguyen.txt) từ thư mục làm việc hiện tại.

## Vì sao có chỗ truyền `a`, chỗ khác truyền `&a`?

Trong `main`, biến `a` có kiểu `int *`. Sau khi đọc tệp, giá trị của `a` là địa chỉ phần tử đầu mảng.

| Lời gọi | Tham số nhận | Việc hàm cần làm |
| --- | --- | --- |
| `docDaySo(tenTep, &a, &n)` | `int **a`, `int *n` | Ghi địa chỉ đầu mảng vào biến con trỏ của `main` và ghi số lượng vào biến `n` của `main`. |
| `sapXepTangDan(a, n)` | `int *a`, `int n` | Sửa giá trị trong chính mảng đã cấp phát. Bản sao địa chỉ đầu mảng đủ để truy cập các phần tử. |
| `hoanDoi(&a[i], &a[viTriNhoNhat])` | `int *x`, `int *y` | Ghi trực tiếp vào hai ô số nguyên trong mảng. |
| `xuatDaySo(a, n)` | `const int *a`, `int n` | Đọc các phần tử qua bản sao địa chỉ đầu mảng và in ra. |

C sao chép giá trị của từng đối số vào tham số. Khi truyền `a` cho hàm sắp xếp, cả hai biến con trỏ chứa cùng địa chỉ, nên đối tượng bị sửa bởi `a[i] = ...` là phần tử trong mảng dùng chung. Khi truyền `&a` cho hàm đọc, bản sao địa chỉ đó trỏ đến chính ô con trỏ của `main`. Gán `*a = mang;` trong hàm đọc sẽ đổi địa chỉ nằm trong ô đó. Ngoài ra, `&a[i]` có kiểu `int *` vì `a[i]` là một số nguyên. `&a` có kiểu `int **` vì `a` là một biến con trỏ.

## Đọc tệp · `docDaySo`

| Dòng | Mã C | Giải thích |
| --- | --- | --- |
| 1–12 | `/* ... */` | Chú thích đầu tệp ghi định dạng dữ liệu, cách chạy và các hàm sẽ dùng. |
| 14 | `#include <stdio.h>` | Cung cấp kiểu `FILE` và khai báo các hàm thao tác tệp, in kết quả. |
| 15 | `#include <stdlib.h>` | Khai báo `malloc` và `free` để làm việc với mảng động. |
| 17–18 | `/* Đọc dãy số ... */` | Mô tả chức năng và quy ước 1 là thành công, 0 là lỗi. |
| 19 | `int docDaySo(const char *tenTep, int **a, int *n)` | Nhận con trỏ tới chuỗi tên tệp và địa chỉ của hai biến cần cập nhật. Kiểu `int` đầu tiên là kiểu của mã kết quả. |
| 20 | `{` | Mở thân hàm đọc tệp. |
| 21 | `FILE *tep;` | Biến sẽ giữ con trỏ tới luồng tệp. |
| 22 | `int *mang;` | Biến tạm sẽ giữ địa chỉ đầu mảng mới cấp phát. |
| 23 | `int i;` | Chỉ số của phần tử đang đọc. |
| 25 | `tep = fopen(tenTep, "r");` | Mở tệp theo tên ở chế độ đọc. |
| 26 | `if (tep == NULL) {` | Kiểm tra xem có mở được tệp không. |
| 27 | `return 0;` | Kết thúc hàm và báo lỗi mở tệp. |
| 28 | `}` | Đóng khối xử lý lỗi mở tệp. |
| 30 | `if (fscanf(tep, "%d", n) != 1 \|\| *n <= 0) {` | Đọc số đầu tiên vào ô do `n` trỏ tới. `%d` cần đối số kiểu `int *`, đúng với tham số `n`. Nếu đọc được một số, kiểm tra số lượng `*n` có dương không. |
| 31 | `fclose(tep);` | Đóng tệp đã mở khi số lượng không hợp lệ. |
| 32 | `return 0;` | Báo lỗi đọc số lượng. |
| 33 | `}` | Đóng khối kiểm tra số lượng. |
| 35 | `mang = (int *)malloc((size_t)(*n) * sizeof(int));` | Đổi số lượng sang kiểu kích thước `size_t` và nhân với số byte của một `int`. `malloc` cấp phát vùng nhớ chưa khởi tạo. `(int *)` ép kiểu địa chỉ trả về và có thể lược bỏ trong C. |
| 36 | `if (mang == NULL) {` | Kiểm tra cấp phát có thành công không. |
| 37 | `fclose(tep);` | Đóng tệp khi cấp phát thất bại. |
| 38 | `return 0;` | Báo lỗi cấp phát. |
| 39 | `}` | Đóng khối xử lý lỗi cấp phát. |
| 41 | `for (i = 0; i < *n; ++i) {` | Duyệt từ chỉ số 0 đến chỉ số `*n - 1`. |
| 42 | `if (fscanf(tep, "%d", &mang[i]) != 1) {` | Đưa địa chỉ của ô thứ `i` để `fscanf` ghi vào đúng vị trí. Nếu hàm trả về khác 1, chưa đọc được một số hợp lệ. |
| 43 | `free(mang);` | Trả vùng nhớ cho hệ thống quản lý bộ nhớ khi dãy đọc bị lỗi. |
| 44 | `fclose(tep);` | Đóng tệp trước khi rời hàm. |
| 45 | `return 0;` | Báo lỗi đọc phần tử. |
| 46 | `}` | Đóng khối xử lý lỗi đọc phần tử. |
| 47 | `}` | Đóng vòng lặp đọc dãy. |
| 49 | `fclose(tep);` | Đóng tệp sau khi đọc đủ phần tử. |
| 50 | `*a = mang;` | Chép địa chỉ đầu mảng vào ô con trỏ `a` của `main`. Vùng nhớ do `malloc` cấp phát tiếp tục tồn tại sau khi biến cục bộ `mang` hết phạm vi. |
| 51 | `return 1;` | Báo đọc tệp thành công. |
| 52 | `}` | Đóng thân hàm đọc tệp. |

## Đổi chỗ hai ô nhớ · `hoanDoi`

| Dòng | Mã C | Giải thích |
| --- | --- | --- |
| 54 | `/* Hoán đổi ... */` | Nêu mục đích của hàm. |
| 55 | `void hoanDoi(int *x, int *y)` | Nhận địa chỉ của hai ô chứa `int`. `void` cho biết hàm thực hiện việc đổi chỗ ngay trong các ô nhớ và không trả về giá trị. |
| 56 | `{` | Mở thân hàm hoán đổi. |
| 57 | `int tam = *x;` | Đọc giá trị trong ô do `x` trỏ tới và giữ lại trước khi ghi đè. |
| 58 | `*x = *y;` | Đọc giá trị từ ô do `y` trỏ tới rồi ghi vào ô do `x` trỏ tới. Địa chỉ trong `x` và `y` giữ nguyên. |
| 59 | `*y = tam;` | Ghi giá trị cũ của ô thứ nhất vào ô thứ hai. |
| 60 | `}` | Đóng thân hàm hoán đổi. |

Ví dụ mảng có `a[0] = 7` và `a[4] = -2`. Với `hoanDoi(&a[0], &a[4])`, biến `tam` giữ `7`, `*x = *y` đưa `-2` vào `a[0]`, rồi `*y = tam` đưa `7` vào `a[4]`. Nếu một hàm chỉ nhận hai `int` theo giá trị, việc gán lại hai tham số chỉ đổi các bản sao trong hàm.

## Sắp xếp chọn · `sapXepTangDan`

| Dòng | Mã C | Giải thích |
| --- | --- | --- |
| 62–63 | `/* Sắp xếp chọn ... */` | Giới thiệu thuật toán. Mỗi lượt chọn phần tử nhỏ nhất trong đoạn chưa sắp xếp và đặt vào đầu đoạn đó. |
| 64 | `void sapXepTangDan(int *a, int n)` | Nhận bản sao địa chỉ mảng và độ dài. Hàm chỉnh sửa trực tiếp nội dung các ô trong mảng. |
| 65 | `{` | Mở thân hàm sắp xếp. |
| 66 | `int i;` | Chỉ số vị trí cần đặt phần tử nhỏ nhất ở lượt hiện tại. |
| 67 | `int j;` | Chỉ số dùng để quét đoạn còn lại. |
| 68 | `int viTriNhoNhat;` | Lưu vị trí đang chứa giá trị nhỏ nhất tìm được. |
| 70 | `for (i = 0; i < n - 1; ++i) {` | Xử lý lần lượt từ đầu mảng đến vị trí áp chót. Phần tử cuối tự ở đúng vị trí sau khi các lượt trước đã chọn xong. Dãy có một phần tử không cần lượt nào. |
| 71 | `viTriNhoNhat = i;` | Dùng phần tử đầu của đoạn chưa sắp xếp làm ứng viên ban đầu. |
| 73 | `for (j = i + 1; j < n; ++j) {` | Quét các phần tử sau vị trí `i` đến cuối mảng. |
| 74 | `if (a[j] < a[viTriNhoNhat]) {` | So sánh giá trị vừa gặp với giá trị nhỏ nhất đang biết. |
| 75 | `viTriNhoNhat = j;` | Ghi lại chỉ số mới khi tìm thấy số nhỏ hơn. |
| 76 | `}` | Đóng khối cập nhật chỉ số. |
| 77 | `}` | Đóng vòng lặp tìm phần tử nhỏ nhất. |
| 79 | `if (viTriNhoNhat != i) {` | Chỉ đổi chỗ nếu phần tử nhỏ nhất nằm ở một ô khác. |
| 80 | `hoanDoi(&a[i], &a[viTriNhoNhat]);` | Truyền địa chỉ hai ô để đặt giá trị nhỏ nhất vào `a[i]`. |
| 81 | `}` | Đóng khối hoán đổi. |
| 82 | `}` | Đóng vòng lặp ngoài. Vị trí `i` vừa được xếp xong và lượt sau bắt đầu từ `i + 1`. |
| 83 | `}` | Đóng thân hàm sắp xếp. |

### Chạy tay với dãy `[7, 3, -2, 8]`

| Lượt | Phần tử nhỏ nhất trong đoạn còn lại | Thao tác | Dãy sau lượt |
| --- | --- | --- | --- |
| `i = 0` | `-2` ở chỉ số 2 | Đổi ô 0 và ô 2. | `[-2, 3, 7, 8]` |
| `i = 1` | `3` ở chỉ số 1 | Giữ nguyên vì đã đúng vị trí. | `[-2, 3, 7, 8]` |
| `i = 2` | `7` ở chỉ số 2 | Giữ nguyên vì đã đúng vị trí. | `[-2, 3, 7, 8]` |

## In dãy · `xuatDaySo`

| Dòng | Mã C | Giải thích |
| --- | --- | --- |
| 85 | `/* Đưa dãy số ... */` | Giới thiệu chức năng in dãy. |
| 86 | `void xuatDaySo(const int *a, int n)` | Nhận địa chỉ đầu mảng và số lượng. `const` bảo vệ các phần tử khỏi việc ghi qua con trỏ này. |
| 87 | `{` | Mở thân hàm in dãy. |
| 88 | `int i;` | Khai báo chỉ số dùng để in từng phần tử. |
| 90 | `for (i = 0; i < n; ++i) {` | Duyệt lần lượt các chỉ số từ 0 đến `n - 1`. |
| 91 | `printf("%d", a[i]);` | In giá trị của phần tử hiện tại bằng định dạng số nguyên `%d`. |
| 92 | `if (i < n - 1) {` | Kiểm tra còn phần tử phía sau không. |
| 93 | `printf(" ");` | In dấu cách giữa hai phần tử. |
| 94 | `}` | Đóng khối in dấu cách. |
| 95 | `}` | Đóng vòng lặp in phần tử. |
| 96 | `printf("\n");` | Xuống dòng sau khi in xong cả dãy. |
| 97 | `}` | Đóng thân hàm in dãy. |

## Điều phối chương trình · `main`

| Dòng | Mã C | Giải thích |
| --- | --- | --- |
| 99 | `int main(void)` | Điểm bắt đầu của chương trình. Hàm không nhận tham số và trả về mã thoát kiểu `int`. |
| 100 | `{` | Mở thân hàm `main`. |
| 101 | `const char *tenTep = "daysonguyen.txt";` | Lưu địa chỉ chuỗi chứa tên tệp dữ liệu. |
| 102 | `int *a = NULL;` | Tạo biến con trỏ sẽ giữ địa chỉ mảng. Ban đầu biến chưa trỏ vào mảng nào. |
| 103 | `int n = 0;` | Tạo biến độ dài, khởi tạo bằng 0. |
| 105 | `if (!docDaySo(tenTep, &a, &n)) {` | Đưa địa chỉ của `a` và `n` để hàm đọc cập nhật. Dấu `!` làm điều kiện đúng khi hàm trả về 0. |
| 106 | `printf("Khong the doc tep %s. ...\n", tenTep);` | In thông báo lỗi với tên tệp thay vào `%s` rồi xuống dòng. |
| 107 | `return 1;` | Thoát chương trình với mã lỗi. |
| 108 | `}` | Đóng khối xử lý lỗi đọc tệp. |
| 110 | `printf("Day so ban dau: ");` | In nhãn cho dữ liệu trước khi xếp. |
| 111 | `xuatDaySo(a, n);` | In dãy theo đúng thứ tự đã đọc. |
| 113 | `sapXepTangDan(a, n);` | Sắp xếp các giá trị trong vùng nhớ mà `a` đang trỏ tới. |
| 115 | `printf("Day so sau khi sap xep tang dan: ");` | In nhãn cho kết quả sau khi xếp. |
| 116 | `xuatDaySo(a, n);` | In dãy đã được sắp xếp. Với tệp mẫu, kết quả là `-2 1 3 3 3 5 7 8 9 10`. |
| 118 | `free(a);` | Giải phóng vùng nhớ của mảng sau khi đã in xong. |
| 119 | `return 0;` | Báo chương trình kết thúc thành công. |
| 120 | `}` | Đóng thân hàm `main`. |
