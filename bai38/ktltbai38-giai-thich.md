# Bài 38 · Danh sách sinh viên trong tệp nhị phân

Chương trình chính là [ktltbai38.c](ktltbai38.c). Mỗi sinh viên được lưu bằng một bản ghi có mã sinh viên, họ tên và điểm trung bình.

## Luồng xử lý

1. `nhapVaGhiDanhSach` mở `sinhvien.dat` bằng chế độ `"wb"`, nhập từng sinh viên rồi ghi bằng `fwrite`.
2. `demSinhVien` lấy kích thước tệp bằng `fseek` và `ftell`. Số sinh viên bằng kích thước tệp chia cho `sizeof(SinhVien)`.
3. Người dùng nhập vị trí `m`, tính từ 1. `docSinhVienThuM` di chuyển tới bản ghi đó bằng:

   ```text
   (m - 1) * sizeof(SinhVien)
   ```

4. Chương trình in thông tin, nhận điểm mới, mở lại tệp bằng `"r+b"` và ghi đè đúng bản ghi thứ `m`.

Các hàm nhập kiểm tra mã và họ tên không rỗng, điểm nằm trong đoạn 0–10, và `m` nằm trong đoạn 1 đến số sinh viên. Mỗi lần chạy, chế độ `"wb"` tạo lại `sinhvien.dat`; dữ liệu của lần chạy trước sẽ bị thay thế.

## Vì sao dùng tệp nhị phân?

`fwrite(&sinhVien, sizeof(SinhVien), 1, tep)` ghi cả cấu trúc trong một lần. Nhờ mọi bản ghi có cùng kích thước, chương trình có thể nhảy thẳng tới sinh viên thứ `m` mà không phải đọc từ đầu tệp.

Tệp này phù hợp để đọc lại bằng chính chương trình đã tạo nó. Cách biểu diễn cấu trúc có thể khác giữa trình biên dịch hoặc hệ máy, nên không dùng định dạng này để trao đổi dữ liệu giữa nhiều nền tảng.

## Biên dịch và chạy

Mở terminal tại thư mục `bai38`:

```text
gcc ktltbai38.c -o ktltbai38
./ktltbai38
```

Trên Windows chạy `ktltbai38.exe`. File [ktltbai38-khong-tach-ham.c](ktltbai38-khong-tach-ham.c) là phiên bản đơn giản hơn, đặt toàn bộ luồng xử lý trong `main`.
