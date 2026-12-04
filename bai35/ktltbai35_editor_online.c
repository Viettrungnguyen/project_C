
//Bài 35(ktltbai35.cpp): Viết chương trình tạo tệp văn bản "songuyen.txt" bằng hàm của ngôn ngữ C để chứa n số nguyên

//nhập vào từ bàn phím. Trong tệp "songuyen.txt", dòng 1 chứa giá trị của n, dòng 2 chứa các số nguyên cách nhau bởi 1 dấu cách. Đọc lại tất cả các số nguyên từ tệp và đưa ra màn hình. Tính TBC các số nguyên.


// tạo 1 tệp văn bản --> tạo 1 file thường, file nhị phân --> tạo file thường
    // 2 dòng 
        // số n --> số lượng phần tử
        // các phần tử cách nhau bởi 1 dấu cách 
// --> công việc chính là đọc --> in ra màn hình các số nguyên trong dãy đó
// tính tbc của các số nguyên 

#include <stdio.h>

/* Hàm 1: Nhập n số nguyên từ bàn phím và ghi vào tệp songuyen.txt */
    // write data 
int ghiTepSoNguyen(const char *tenTep) {
    // khai báo n 
    int n, x;

    // 
    printf("Nhap so luong phan tu n: ");
   // trả về 0 hoặc 1 (scanf("%d", &n) != 1) : có scanf được hay không, nếu scan được thì sẽ trả về 1 
    // nếu mà không nhập được hoặc nhập n âm thì in ra màn hình câu bên dưới và return 0 --> thoát luôn hàm --> fast return --> check đến đâu lỗi thì bỏ luôn ko làm nữa 
    // 
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Gia tri n khong hop le (phai la so nguyen duong).\n");
        return 0;
    }
    
   // mở tệp với mode w: write: ghi thông tin vào file --> ghi n
    FILE *tep = fopen(tenTep, "w");
    if (tep == NULL) {
        printf("Khong the tao tep %s.\n", tenTep);
        return 0;
    }

    
    /* Dòng 1 của tệp chứa giá trị của n */
    // sau khi chạy câu lệnh này thì tệp đang có dạng n và dấu xuống dòng \n
    fprintf(tep, "%d\n", n);

    /* Dòng 2 của tệp chứa n số nguyên cách nhau bởi 1 dấu cách */
    printf("Nhap %d so nguyen: ", n);
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &x) != 1) {
            printf("Du lieu nhap vao khong phai so nguyen.\n");
            fclose(tep); // tràn bộ nhớ hoặc tệp đang mở không thể đóng chương trình 
            return 0; // return là thoát hàm 
        }
        fprintf(tep, "%d ", x); // ghi số vừa nhập vào

        // không thêm dấu cách ở thằng cuối
        if (i < n - 1) {
            fprintf(tep, " "); // Tránh dư khoảng trắng ở cuối dòng
        }

      //  1 2 5 8 9 7
    }
    fprintf(tep, "\n");

    fclose(tep); // Đóng tệp để đẩy toàn bộ dữ liệu từ bộ đệm xuống đĩa
    return 1;
}

/* Hàm 2: Đọc lại các số từ tệp, in ra màn hình và tính trung bình cộng */
void docVaTinhTBC(const char *tenTep) {
    // open file với tên tệp được truyền vào và dùng mode --> read --> chỉ cần đọc thông tin thôi 
    FILE *tep = fopen(tenTep, "r");
    
    if (tep == NULL) {
        printf("Khong the mo tep %s de doc.\n", tenTep);
        return;
    }

    // n của nó là gì --> đọc từ file 
    int n, temp;
    long long tong = 0; // Dùng long long để tránh tràn số khi tổng lớn


    // fscanf tương tự scanf là scan được hay không  --> có thừa hay không thì 
    // gọi là thừa thì cũng được --> file tạo mình đã làm rồi
    // xử lý exception là có thể sẽ bị người dùng người ta thay đổi thông tin trong file trước khi mà mình kịp đọc ---> check lại cho cẩn 
    if (fscanf(tep, "%d", &n) != 1 || n <= 0) {
        printf("Dinh dang tep %s khong hop le.\n", tenTep); // n > 0 hoặc n nó phải là số nguyên 
        fclose(tep);
        return ;
    }

    printf("\nCac so nguyen doc tu tep %s (%d so): ", tenTep, n);
    for (int i = 0; i < n; i++) {
        if (fscanf(tep, "%d", &temp) != 1) {
            printf("\nTep bi thieu du lieu!\n");
            fclose(tep);
            return;
        }
        // in ra màn hình các số trong tệp 
        printf("%d ", temp);

        // cộng tổng 
        tong += temp;
    }
    // đóng tệp lại 
    fclose(tep);

    /* Ép kiểu (double) trước khi chia để lấy phần thập phân */
    double tbc = (double)tong / n;
    printf("\nTrung binh cong cac so nguyen: %.2f\n", tbc);
}

int main(void) {
    // con trỏ file 
    const char *tenTep = "songuyen.txt";

    // tạo tệp --> đã ghi được tệp xuống bộ nhớ 
    if (ghiTepSoNguyen(tenTep)) {
        //đọc tệp và tính tbc
        docVaTinhTBC(tenTep);

        // sau khi chạy xong hàm này thì in ra kết quả
        
    }

    return 0;
}