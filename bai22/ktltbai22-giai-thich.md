# Bài 22 · Liệt kê các số nguyên tố từ 1 đến n

Mở [ktltbai22.c](ktltbai22.c) và đối chiếu cột **Dòng** với số dòng trong trình soạn thảo. Các dòng trống dùng để tách các đoạn cho dễ đọc.

## Phần đầu tệp và hàm `laSoNguyenTo`

| Dòng | Mã C | Giải thích |
| --- | --- | --- |
| 1–12 | `/* ... */` | Khối chú thích ghi tên bài, cách biên dịch, cách nhập và định nghĩa số nguyên tố. Trình biên dịch bỏ qua nội dung trong khối. |
| 14 | `#include <stdio.h>` | Nạp khai báo của các hàm nhập xuất chuẩn. Bài này dùng `printf` để in và `scanf` để nhập. |
| 16 | `/* Trả về 1 ... */` | Ghi quy ước của hàm. Giá trị `1` nghĩa là có, `0` nghĩa là không. |
| 17 | `int laSoNguyenTo(int n)` | `int` đầu tiên là kiểu kết quả. `int n` là tham số nhận một bản sao của số cần kiểm tra. Khi gọi `laSoNguyenTo(i)`, giá trị hiện tại của `i` được chép vào `n` của hàm. |
| 18 | `{` | Mở thân hàm. |
| 19 | `int i;` | Khai báo biến cục bộ dùng làm ước thử. Biến này nhận giá trị đầu tiên ở dòng 27. |
| 21 | `if (n < 2) {` | Kiểm tra trường hợp số âm, `0` và `1`. Số nguyên tố phải lớn hơn hoặc bằng `2`. |
| 22 | `return 0;` | Kết thúc hàm ngay và báo rằng số đang xét không phải số nguyên tố. |
| 23 | `}` | Đóng khối `if`. |
| 25–26 | `/* Chỉ cần thử ... */` | Ghi lý do giới hạn số lượng ước thử và dùng phép chia để tránh tràn khi nhân. |
| 27 | `for (i = 2; i <= n / i; ++i) {` | Bắt đầu thử từ `2`. Trước mỗi lượt, kiểm tra còn trong giới hạn hay không. Sau mỗi lượt, tăng `i` thêm 1. Với các số dương đang xét, `i <= n / i` tương đương điều kiện toán học `i × i <= n`. |
| 28 | `if (n % i == 0) {` | `%` lấy số dư của phép chia nguyên. Số dư bằng 0 nghĩa là `i` là ước của `n`. |
| 29 | `return 0;` | Đã tìm được một ước khác 1 và khác chính `n`, nên kết thúc hàm và trả về 0. |
| 30 | `}` | Đóng khối kiểm tra chia hết. |
| 31 | `}` | Đóng vòng lặp thử ước. |
| 33 | `return 1;` | Hàm đi đến dòng này khi `n >= 2` và chưa tìm thấy ước nào trong phạm vi cần thử. |
| 34 | `}` | Đóng thân hàm `laSoNguyenTo`. |

### Vì sao chỉ thử đến căn bậc hai?

Nếu một số có thể viết thành tích của hai số nguyên lớn hơn 1, ít nhất một thừa số phải nhỏ hơn hoặc bằng căn bậc hai của nó. Ví dụ `35 = 5 × 7`, thử đến `5` đã tìm ra ước. Với `25`, điều kiện `5 <= 25 / 5` vẫn đúng, nên hàm kiểm tra cả ước bằng đúng căn bậc hai. Dùng phép chia tránh tạo tích `i * i` có thể vượt giới hạn kiểu `int`.

## Hàm `main`

| Dòng | Mã C | Giải thích |
| --- | --- | --- |
| 36 | `int main(void)` | Chương trình bắt đầu ở đây. `void` trong cặp ngoặc cho biết hàm không nhận tham số. Giá trị `int` trả về là mã thoát của chương trình. |
| 37 | `{` | Mở thân hàm `main`. |
| 38 | `int n;` | Tạo một ô nhớ kiểu `int` để nhận giới hạn do người dùng nhập. |
| 39 | `int i;` | Tạo biến chạy từ `2` đến `n`. Đây là biến cục bộ của `main`, riêng với `i` trong hàm kiểm tra. |
| 40 | `int daTimThay = 0;` | Tạo biến đánh dấu. Ban đầu chưa in số nguyên tố nào nên đặt bằng `0`. |
| 42 | `printf("Nhap n (n >= 1): ");` | In lời nhắc nhập `n`. |
| 43 | `if (scanf("%d", &n) != 1 \|\| n < 1) {` | `%d` yêu cầu đọc một `int`. `&n` là địa chỉ của ô `n`, có kiểu `int *`, để `scanf` ghi số vào đó. Hàm trả về `1` khi gán được một giá trị. Toán tử HOẶC kiểm tra lỗi đọc hoặc giá trị nhỏ hơn 1. Nếu đọc lỗi, C bỏ qua vế `n < 1`, vì vế đầu đã đúng. |
| 44 | `printf("Du lieu khong hop le...\n");` | In thông báo lỗi. `\n` đưa con trỏ màn hình xuống dòng. |
| 45 | `return 1;` | Thoát chương trình với mã lỗi. |
| 46 | `}` | Đóng khối xử lý dữ liệu không hợp lệ. |
| 48 | `printf("Cac so nguyen to ... %d la:\n", n);` | In tiêu đề kết quả. `%d` tại đây được thay bằng giá trị của `n`. `printf` chỉ cần giá trị để in, vì vậy đối số là `n`. |
| 49 | `for (i = 2; i <= n; ++i) {` | Duyệt các ứng viên từ `2`, bao gồm cả `n`. Với `n = 1`, vòng lặp có 0 lượt. |
| 50 | `if (laSoNguyenTo(i)) {` | Gọi hàm kiểm tra. Trong điều kiện `if`, `1` được xem là đúng và `0` là sai. |
| 51 | `printf("%d ", i);` | In số nguyên tố vừa tìm được, kèm một dấu cách. |
| 52 | `daTimThay = 1;` | Ghi nhận rằng chương trình đã in ít nhất một số nguyên tố. |
| 53 | `}` | Đóng khối in một số nguyên tố. |
| 54 | `}` | Đóng vòng lặp duyệt các ứng viên. |
| 56 | `if (!daTimThay) {` | `!` là phép phủ định. Điều kiện đúng khi `daTimThay` vẫn bằng `0`. |
| 57 | `printf("Khong co");` | In thông báo cho trường hợp không tìm thấy số nguyên tố. |
| 58 | `}` | Đóng khối xử lý trường hợp không có kết quả. |
| 59 | `printf("\n");` | Xuống dòng sau khi in dãy hoặc thông báo. |
| 61 | `return 0;` | Báo chương trình kết thúc thành công. |
| 62 | `}` | Đóng thân hàm `main`. |

## Ví dụ chạy tay với `n = 10`

`scanf` ghi `10` vào ô `n` của `main`. Đến lượt `i = 9`, lời gọi `laSoNguyenTo(9)` đưa bản sao của `9` vào hàm. Phép `9 % 2` cho dư 1 và `9 % 3` cho dư 0, nên hàm trả về `0`. `main` bỏ qua dòng in và tiếp tục xét `10`. Dãy kết quả là `2 3 5 7`.
