# Bài 37 · Thay phần tử trong tệp nhị phân

Đọc cùng [mã nguồn chính](ktltbai37.c), [tệp dữ liệu mẫu](songuyen.dat) hoặc [bản chạy online](ktltbai37_editor_online.c).

## Yêu cầu của đề

Tệp `songuyen.dat` đã chứa `n` số nguyên liên tiếp theo dạng nhị phân. Nhập vị trí `k` và giá trị mới `x`, rồi ghi đè phần tử thứ `k`. Vị trí tính từ `1` đến `n`. Tệp chỉ chứa dữ liệu của từng `int`, nên chương trình suy ra `n` từ kích thước tệp.

## Phương pháp từng bước

1. **Mở tệp có sẵn trong `main`.** `fopen(tenTep, "rb+")` mở tệp nhị phân để đọc và cập nhật. Chương trình kiểm tra `tep == NULL` trước khi dùng. Vì `songuyen.dat` là đường dẫn tương đối, chương trình tìm tệp trong thư mục làm việc hiện tại.
2. **Đếm số phần tử bằng `demSoNguyen`.** Đưa vị trí đọc ghi tới cuối tệp bằng `fseek(tep, 0, SEEK_END)`. `ftell(tep)` cho biết vị trí đó cách đầu tệp bao nhiêu byte. Kích thước phải chia hết cho `sizeof(int)` vì mỗi phần tử chiếm đúng chừng đó byte. Lấy tổng số byte chia cho `sizeof(int)` để tính `n`. Nếu tệp rỗng, có số byte dư hoặc gặp lỗi khi xác định kích thước, `main` dừng trước khi ghi.
3. **Nhập `k` và `x`.** `scanf("%ld", &k)` đọc `k` kiểu `long` và chương trình kiểm tra `1 <= k <= n`. Sau đó `scanf("%d", &x)` đọc giá trị mới kiểu `int`.
4. **Tính vị trí và ghi bằng `thayPhanTu`.** Có `k - 1` phần tử trước phần tử cần sửa. Tính `viTri = (k - 1) * sizeof(x)`, với `sizeof(x)` bằng `sizeof(int)`. `fseek(tep, viTri, SEEK_SET)` di chuyển đến vị trí tính từ đầu tệp. `fwrite(&x, sizeof(x), 1, tep)` lấy dữ liệu ở địa chỉ `&x` để ghi đúng một phần tử. Vì `k` đã nằm trong phạm vi tệp, dữ liệu được ghi đè tại vị trí đó và số phần tử không đổi.
5. **Đóng tệp và kiểm tra kết quả.** Bản chạy trên máy chỉ in thông báo thành công sau khi cả thao tác ghi và thao tác đóng tệp thành công. Bản online đọc lại dãy để in kết quả trước khi đóng tệp.

Bản chạy trên máy đếm phần tử qua kích thước tệp rồi nhảy thẳng tới ô cần sửa. Nó chỉ cần các biến như `k` và `x`, nên không cần cấp phát mảng bằng `malloc` hay `calloc`.

## Chạy tay với tệp mẫu

Giả sử `sizeof(int) == 4` như tệp mẫu đi kèm. Tệp dài `20` byte, nên `n = 20 / 4 = 5`.

| Vị trí `k` | Giá trị ban đầu | Vị trí byte tính từ đầu tệp |
| --- | --- | --- |
| `1` | `10` | `0` |
| `2` | `20` | `4` |
| `3` | `30` | `8` |
| `4` | `40` | `12` |
| `5` | `50` | `16` |

Nếu nhập `k = 3` và `x = -7`, chương trình tính `(3 - 1) * 4 = 8` rồi ghi giá trị mới từ byte số `8` đến byte số `11`. Đọc lại dãy sẽ được `10 20 -7 40 50`.

## Các hàm thư viện và ví dụ

### `fopen` và các chế độ mở tệp

`fopen` trả về `FILE *` khi mở thành công và `NULL` khi thất bại. Ký tự `b` chọn chế độ nhị phân, phù hợp với dữ liệu ghi trực tiếp từ một biến `int`.

| Lệnh | Tác dụng |
| --- | --- |
| `fopen("songuyen.dat", "rb+")` | Mở tệp nhị phân có sẵn để đọc và ghi. Các byte đang có được giữ lại khi mở. |
| `fopen("songuyen.dat", "wb")` | Tạo tệp nhị phân để ghi hoặc xóa nội dung cũ khi mở thành công. Bản online dùng chế độ này khi tạo lại dãy mẫu. |
| `fopen("songuyen.dat", "rb")` | Mở tệp nhị phân có sẵn chỉ để đọc, chẳng hạn khi viết một chương trình riêng để kiểm tra dãy. |

### `fseek`, `ftell`, `fwrite`, `fread` và `fclose`

| Lệnh | Tác dụng |
| --- | --- |
| `fseek(tep, 0, SEEK_END)` | Đưa vị trí đọc ghi đến cuối tệp. `fseek` trả về `0` khi thành công. |
| `ftell(tep)` | Lấy vị trí hiện tại. Với tệp nhị phân trong bài, giá trị là số byte tính từ đầu tệp. Kết quả `-1L` báo lỗi. |
| `fseek(tep, 8, SEEK_SET)` | Đến vị trí byte số `8` tính từ đầu tệp. Đây là vị trí phần tử thứ ba nếu mỗi `int` chiếm bốn byte. |
| `fwrite(&x, sizeof(x), 1, tep)` | Ghi một phần tử kích thước `sizeof(x)` từ địa chỉ `&x`. Hàm trả về số phần tử đã ghi, nên bài kiểm tra kết quả bằng `1`. |
| `fread(&so, sizeof(so), 1, tep)` | Đọc một phần tử từ tệp vào biến `so`. Bản online lặp lệnh này để in dãy trước và sau khi sửa. Kết quả `1` cho biết đã đọc đủ một phần tử. |
| `fclose(tep)` | Đóng tệp và hoàn tất thao tác ghi còn trong bộ đệm. Kết quả `0` báo thành công. |

Ví dụ sau minh họa hai thao tác bên trong `thayPhanTu`. Giả sử `tep` đã mở thành công và tệp có ít nhất ba phần tử.

```c
int x = -7;
long viTri = 2L * (long)sizeof(x);

if (fseek(tep, viTri, SEEK_SET) == 0 &&
    fwrite(&x, sizeof(x), 1, tep) == 1) {
    /* Đã ghi một số nguyên. Tiếp tục kiểm tra kết quả khi đóng tệp. */
}
```

Trong bản online, `docVaInDaySo` gọi `fseek(tep, 0, SEEK_SET)` trước khi gọi `fread`. Lệnh này đưa vị trí đọc về đầu tệp và thực hiện bước chuyển từ ghi sang đọc trên cùng luồng tệp cập nhật.

## Chạy thử trên Windows

Mở terminal trong thư mục `bai37` để chương trình tìm thấy `songuyen.dat`, rồi dùng GCC.

```powershell
gcc -std=c11 -Wall -Wextra ktltbai37.c -o ktltbai37.exe
.\ktltbai37.exe
```

Nhập `3` rồi nhập `-7`. Màn hình in `Da thay phan tu thu 3 bang -7.`. Bản chạy trên máy sửa trực tiếp `songuyen.dat`, nên lần chạy sau sẽ dùng dãy đã cập nhật.

Để chạy online, dán nội dung [ktltbai37_editor_online.c](ktltbai37_editor_online.c) vào Programiz C, bấm **Run** và nhập `3 -7`. Bản này tự tạo dãy `10 20 30 40 50` mỗi lần chạy và in dãy sau khi sửa là `10 20 -7 40 50`.
