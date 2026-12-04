# Bài 36 · Đọc hai điểm và tính khoảng cách

Chương trình chính nằm trong [ktltbai36.c](ktltbai36.c). Tệp [input-bai36.txt](input-bai36.txt) chứa tên điểm, hoành độ và tung độ; kết quả được ghi vào [output-bai36.txt](output-bai36.txt).

## Cách làm

Kiểu `Diem` gom ba thông tin của một điểm: tên, tọa độ `x` và tọa độ `y`. Hàm `docHaiDiem` mở tệp bằng chế độ `"r"` rồi dùng định dạng `" %c%lf%lf"` để đọc mỗi dòng. Dấu cách trước `%c` bỏ qua ký tự trắng còn `%lf` dùng để đọc một biến `double`.

Khoảng cách được tính theo công thức:

```text
AB = sqrt((xB - xA)^2 + (yB - yA)^2)
```

Hàm `ghiKetQua` mở tệp bằng chế độ `"w"`. Chế độ này tạo tệp nếu chưa có và thay nội dung cũ nếu tệp đã tồn tại. `%g` in tọa độ gọn như đề bài, còn `%.2f` làm tròn khoảng cách đến hai chữ số sau dấu thập phân.

## Biên dịch và chạy

Mở terminal tại thư mục `bai36`:

```text
gcc ktltbai36.c -o ktltbai36 -lm
./ktltbai36
```

Trên Windows chạy `ktltbai36.exe`. Với dữ liệu mẫu, `sqrt(1.25)` xấp xỉ `1.118...`, nên tệp kết quả ghi `AB = 1.12`.

File [ktltbai36-khong-tach-ham.c](ktltbai36-khong-tach-ham.c) thực hiện cùng yêu cầu nhưng đặt toàn bộ xử lý trong `main`.
