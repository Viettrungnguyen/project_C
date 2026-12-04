# Bài 35 · Ghi và đọc dãy số nguyên trong tệp văn bản

Đọc cùng [mã nguồn chính](ktltbai35.c) hoặc [bản chạy online](ktltbai35_editor_online.c).

## Yêu cầu của đề

Nhập số nguyên dương `n` và `n` số nguyên. Tạo tệp `songuyen.txt` với `n` ở dòng đầu và dãy số ở dòng thứ hai. Hai số liền nhau cách nhau đúng một dấu cách. Sau đó mở lại tệp, in các số vừa đọc và tính trung bình cộng.

## Phương pháp từng bước

1. **Nhập và kiểm tra `n` trong `main`.** `scanf("%d", &n)` trả về `1` khi đọc được một số nguyên. Chương trình yêu cầu `n > 0` để có ít nhất một phần tử và tránh chia cho 0. Điều kiện `(size_t)n > SIZE_MAX / sizeof(*daySo)` kiểm tra trước khi nhân để số byte cần cấp phát nằm trong phạm vi của `size_t`.
2. **Cấp phát rồi nhập đủ dãy bằng `nhapDaySo`.** `malloc((size_t)n * sizeof(*daySo))` xin bộ nhớ cho `n` phần tử `int`. Vòng lặp nhập vào các ô từ `daySo[0]` đến `daySo[n - 1]`. Biểu thức `&daySo[i]` là địa chỉ của ô hiện tại, nơi `scanf` sẽ lưu giá trị. Việc nhập diễn ra trước khi mở tệp, nên một lần nhập sai sẽ không ghi đè tệp cũ.
3. **Ghi hai dòng bằng `ghiDaySo`.** Mở tệp với `fopen(tenTep, "w")`. Ghi `n` rồi xuống dòng. Với `i == 0`, dùng chuỗi rỗng trước số đầu tiên. Với các chỉ số còn lại, dùng `" "` để thêm một dấu cách trước mỗi số. Cuối cùng, `fputc('\n', tep)` kết thúc dòng thứ hai. `main` gọi `free(daySo)` sau khi hàm ghi trả về vì dãy sẽ được đọc lại từ tệp.
4. **Mở lại và đọc bằng `docVaInDaySo`.** Mở tệp ở chế độ `"r"`, đọc `n` từ tệp, rồi lặp đúng `n` lần. Mỗi lần, `fscanf` đọc một số vào biến `so`, chương trình in số đó và cộng dồn vào `tong`. `%d` tự bỏ qua dấu cách và dấu xuống dòng trước mỗi số, nên cùng một cách đọc dùng được cho cả hai dòng.
5. **Tính và trả kết quả.** `tong` có kiểu `long double`, nên `tong / n` là phép chia số thực. Hàm nhận `&trungBinh` từ `main` và gán qua `*trungBinh` để ghi kết quả vào biến đó. `main` in kết quả bằng `printf` sau khi đọc tệp thành công.

Mỗi lượt nhập, ghi và đọc đều xử lý `n` số. Thời gian tăng theo `n`, và mảng dùng thêm `n * sizeof(int)` byte trong giai đoạn nhập và ghi.

## Các hàm thư viện và ví dụ

### `fopen`, `fprintf`, `fscanf` và `fclose`

`fopen(tenTep, cheDo)` trả về con trỏ `FILE *` để thao tác với tệp. Nếu mở thất bại, nó trả về `NULL`.

| Lệnh | Ý nghĩa trong bài |
| --- | --- |
| `fopen("songuyen.txt", "w")` | Mở để ghi văn bản. Tạo tệp nếu chưa có. Nếu đã có tệp, nội dung cũ bị xóa ngay khi mở thành công. |
| `fopen("songuyen.txt", "r")` | Mở tệp văn bản có sẵn để đọc. |
| `fprintf(tep, "%d\n", 4)` | Ghi ký tự `4` và dấu xuống dòng vào tệp. Kết quả âm báo lỗi ghi. |
| `fscanf(tep, "%d", &so)` | Đọc một số nguyên từ tệp vào biến `so`. Kết quả `1` cho biết đã gán thành công một giá trị. |
| `fputc('\n', tep)` | Ghi một ký tự xuống dòng. Kết quả `EOF` báo lỗi. |
| `fclose(tep)` | Đóng tệp và hoàn tất việc đẩy dữ liệu ghi còn trong bộ đệm. Kết quả `0` báo thành công. |

Ví dụ `fprintf(tep, "%s%d", " ", -3)` ghi một dấu cách rồi ghi `-3`. Trong hàm `ghiDaySo`, phần `%s` nhận chuỗi rỗng khi đang ghi số đầu tiên.

### `malloc`, `calloc` và `free`

Các hàm này được khai báo trong `<stdlib.h>`.

| Lệnh ví dụ | Ý nghĩa |
| --- | --- |
| `malloc(3 * sizeof(int))` | Cấp phát đủ số byte cho ba `int`. Cần gán giá trị trước khi đọc các ô vì vùng nhớ chưa được khởi tạo. |
| `calloc(3, sizeof(int))` | Cấp phát ba ô kích thước `sizeof(int)` và đặt mọi byte về 0. Vì vậy ba phần tử `int` ban đầu có giá trị `0`. |
| `free(a)` | Giải phóng vùng nhớ do `malloc` hoặc `calloc` cấp phát. Chỉ dùng `a[i]` khi vùng nhớ còn được cấp phát. |

Cả `malloc` và `calloc` trả về `NULL` khi cấp phát thất bại. Bài 35 dùng `malloc` vì `nhapDaySo` gán giá trị cho từng ô trước khi chương trình sử dụng chúng. Ví dụ dưới đây minh họa khi nào đọc được giá trị đầu tiên của mỗi mảng.

```c
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int *a = malloc(3 * sizeof(*a));
    int *b = calloc(3, sizeof(*b));

    if (a == NULL || b == NULL) {
        free(a);
        free(b);
        return 1;
    }

    a[0] = 7;
    printf("%d %d\n", a[0], b[0]); /* In 7 và 0. */

    free(a);
    free(b);
    return 0;
}
```

### `printf`, `scanf` và `fflush(stdout)`

`printf` in lời nhắc và kết quả ra màn hình. `scanf` đọc từ bàn phím trong khi `fscanf` đọc từ luồng tệp chỉ định. `fflush(stdout)` đẩy lời nhắc ra màn hình trước khi `scanf` chờ nhập, kể cả khi lời nhắc chưa xuống dòng.

## Chạy thử trên Windows

Mở terminal trong thư mục `bai35` và dùng GCC.

```powershell
gcc -std=c11 -Wall -Wextra ktltbai35.c -o ktltbai35.exe
.\ktltbai35.exe
```

Nhập `4`, rồi nhập `2 -3 7 4`. Tệp `songuyen.txt` được tạo trong thư mục làm việc và có hai dòng sau.

```text
4
2 -3 7 4
```

Màn hình in `Day so doc tu tep: 2 -3 7 4` và `Trung binh cong: 2.5` vì tổng bằng `10` và có `4` phần tử.

Để chạy online, dán nội dung [ktltbai35_editor_online.c](ktltbai35_editor_online.c) vào Programiz C, bấm **Run** và nhập cùng dữ liệu.

## Phiên bản đơn giản dùng hai hàm

Mở [bản đơn giản chạy trên máy](ktltbai35-don-gian.c) hoặc [bản đơn giản chạy online](ktltbai35-don-gian_editor_online.c). Cả hai xử lý từng số bằng biến `so`, nên chỉ dùng một lượng bộ nhớ cố định dù `n` tăng.

1. **`nhapVaGhiDaySo`** nhập `n` và kiểm tra `n > 0`, rồi mở tệp ở chế độ `"w"`. Hàm ghi `n` ở dòng đầu, sau đó dùng một vòng lặp để nhập và ghi ngay từng số. Biểu thức `i == n - 1 ? '\n' : ' '` chọn dấu xuống dòng sau số cuối và dấu cách sau các số còn lại. Hàm đóng tệp sau khi ghi.
2. **`docVaTinhTrungBinh`** mở lại tệp ở chế độ `"r"`, đọc `n` rồi đọc, in và cộng dồn từng số. Tổng có kiểu `long long` để chứa các tổng lớn trên hệ dùng `int` 32 bit. Phép chia `(double)tong / n` cho kết quả có phần thập phân, chẳng hạn `10 / 4` thành `2.5` khi chuyển `tong` sang `double` trước khi chia.
3. **`main`** gọi lần lượt hai hàm. Mỗi hàm trả về `1` khi thành công và `0` khi có lỗi. `main` dựa vào kết quả đó để báo lỗi.

Ở bản đơn giản, tệp được mở ngay sau khi nhập `n` hợp lệ. Nếu nhập sai ở giữa dãy, `songuyen.txt` có thể chứa phần dữ liệu đã ghi tới thời điểm báo lỗi.

```powershell
gcc -std=c11 -Wall -Wextra ktltbai35-don-gian.c -o ktltbai35-don-gian.exe
.\ktltbai35-don-gian.exe
```

Nhập `4 2 -3 7 4` để kiểm tra. Bản online cũng nhận cùng dữ liệu khi dán vào Programiz C và bấm **Run**.
