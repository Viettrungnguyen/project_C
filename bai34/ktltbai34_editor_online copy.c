
///Bài 34(ktltbai34.cpp): Tạo tệp nhị phân "sothuc.dat" chứa n số thực nhập vào từ bàn phím.
//Đọc lại tất cả các số thực từ tệp và đưa ra màn hình. Tính TBC của các số thực. Nhập thêm số thực x và ghi vào cuối tệp.

    // tạo tệp --> tự viết hàm tạo tệp nhị phân "sothuc.dat" --> oke 
    // data của tệp là các số thực: nhập từ bàn phím --> oke 
    // yêu cầu: đọc --> in ra màn hình. --> doing 
    // tính TBC các số thực (double hoặc float --> double rộng)
    // thêm số thực x và ghi vào cuối tệp

    // --> tạo tệp --> chưa data nhập từ bàn phím , số lượng phần tử n chưa xác định --> cấp phát động  (calloc malloc)
   // --> tệp nhị phân --> tìm được số lượng phần tử: sizeof(file) / sizeof(int) --> bao nhiêu phần tử 


/* Bai 34 - Dan toan bo ma vao trinh bien dich C online va bam Run. */
#include <stdio.h>

/* 1. Ham nhap n so thuc tu ban phim va ghi vao tep nhi phan */
int taoTepSoThuc(const char *tenTep) {
    int n;
    double so;

    printf("Nhap so luong phan tu n: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        fprintf(stderr, "Gia tri n khong hop le (phai la so nguyen duong).\n"); // fast return --> sai thì không xử lý tiếp 
        return 0;
    }

    FILE *tep = fopen(tenTep, "wb"); // write binary
    if (tep == NULL) {
        fprintf(stderr, "Khong tao duoc tep %s.\n", tenTep);
        return 0;
    }

    printf("Nhap %d so thuc: ", n);
    for (int i = 0; i < n; i++) {
        // nếu scan thất bại thì
        if (scanf("%lf", &so) != 1) {
            fprintf(stderr, "Du lieu nhap vao khong phai so thuc.\n"); // in ra lỗi
            fclose(tep); // close tệp 
            return 0;
        }
        if (fwrite(&so, sizeof(double), 1, tep) != 1) {
            fprintf(stderr, "Loi khi ghi du lieu xuong tep.\n");
            fclose(tep);
            return 0;
        }
    }

    // ghi n phần tử vào file thành công --> hoàn tất công việc của hàm này rồi --> taoTepSoThuc --> xong và mình đóng tệp được rồi,
    return fclose(tep) == 0;
}

/* 2. Ham doc toan bo so thuc tu tep, in ra man hinh va tinh TBC */


int docVaTinhTBC(const char *tenTep) {
    FILE *tep = fopen(tenTep, "rb"); // read binary để đọc tệp 
    if (tep == NULL) {
        fprintf(stderr, "Khong mo duoc tep %s de doc.\n", tenTep);
        return 0;
    }

    // khai báo biến tên là số số --> chạy 1 vòng while cứ tới số nào thì in số đó ra. 
    double so, tong = 0.0;
    long dem = 0;
//--> vì tệp nhị phân thì không biết số lượng mà phải đọc từng số ra 
    printf("Cac so thuc trong tep %s: ", tenTep);
    while (fread(&so, sizeof(double), 1, tep) == 1) {
        printf("%.2f ", so);
        tong += so;
        dem++; // đếm số lượng phần tử sẽ tăng lên --> phục vụ cho mục đích tính TBC 
        // (a1 + ... + an)/n --> tong/dem
    }

    // ferror (nó sẽ trả về 1 nếu file có lỗi)
    int coLoiDoc = ferror(tep);
    fclose(tep);

    // 
    if (coLoiDoc || dem == 0) {
        fprintf(stderr, "\nTep rong hoac gap loi khi doc du lieu.\n");
        return 0;
    }

    printf("\nTrung binh cong (%ld so): %.2f\n", dem, tong / dem);
    return 1;
}

/* 3. Ham nhap them so thuc x va ghi noi tiep vao cuoi tep */
int ghiThemCuoiTep(const char *tenTep) {
    double x; // thêm x thì phải khai báo 1 biến lưu giá trị x nhập từ bàn phím 
    printf("\nNhap them so thuc x de ghi vao cuoi tep: ");
    if (scanf("%lf", &x) != 1) {
        fprintf(stderr, "Gia tri x khong hop le.\n");
        return 0;
    }

    /* Mo tep o che do "ab" (append binary) de ghi noi vao cuoi tep */
    FILE *tep = fopen(tenTep, "ab"); // append
    if (tep == NULL) {
        fprintf(stderr, "Khong mo duoc tep %s de ghi them.\n", tenTep);
        return 0;
    }
// ghi vào cuối tệp --> ab --> m ko muốn thay đổi gì ở những data cũ 
    // 1010101010101010 --> giữ nguyên 1010101010101010||||0101010 
    int thanhCong = (fwrite(&x, sizeof(double), 1, tep) == 1);
    return (fclose(tep) == 0) && thanhCong;
}

int main(void) {
    const char *tenTep = "sothuc.dat"; // sothuc.dat
    

    /* Buoc 1: Nhap n so thuc va ghi vao tep nhi phan */
    if (!taoTepSoThuc(tenTep)) {
        printf("Tạo tệp lỗi\n");
        return 1;
    }
    // đến đây là mình đã có tệp sothuc.dat số thực rồi 

    /* Buoc 2: Doc lai cac so tu tep, in ra man hinh va tinh TBC */
    printf("\n--- KET QUA DOC LAN 1 ---\n");
    if (!docVaTinhTBC(tenTep)) {
        return 1;
    }

    /* Buoc 3: Nhap them so thuc x va ghi vao cuoi tep */
    if (!ghiThemCuoiTep(tenTep)) {
        return 1;
    }

    /* Doc lai tep lan nua de xac nhan x da duoc ghi them vao cuoi */
    printf("\n--- KET QUA DOC LAN 2 (SAU KHI THEM X) ---\n");
    if (!docVaTinhTBC(tenTep)) {
        return 1;
    }

    return 0;
}