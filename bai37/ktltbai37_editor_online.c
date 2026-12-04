// Bài 37(ktltbai37.cpp): Cho một tệp nhị phân "songuyen.dat" chứa các phần tử là số nguyên. Thay thế phần tử thứ k bằng giá trị x nhập vào từ bàn phím (1 <= k <= n, trong đó n là số phần tử trên tệp).

// nó cho mình 1 tệp nhị phân songuyen.dat --> tệp nhị phân 
// có chứa các phần tử là số nguyên --> chỉ có 1 dòng --> các số nguyên --> tìm size --> n là bao nhiêu ?? 

// in ra xem trong mảnh đó có các số nguyên là 
// có 1 hàm tìm phần tử thứ k (mình tự nhập) và thay thế bằng 1 số khác --> mình tự nhập 


//010101010101010101010101010
//kích thước của file --> chắc chắn mình biết --> 10 bit 
//kích thước của 1 phần tử --> size of int --> 2 bit 

// --> có 5 phần tử 


/* Bai 37 - Dan toan bo ma vao trinh bien dich C online va bam Run. */
#include <stdio.h>

/* 1. Ham tao tep nhi phan mau de chay tren editor online */
// khi đi thi chỉ cần khi họ không cho tệp --> nếu như cho rồi thì đọc trực tiếp không cần hàm này 

// tệp là thường hay nhị phân --> nhị phân thì phải biết được kiểu dữ liệu của 1 phần tử --> tính số lượng và biết cách đọc
// đọc file, tìm được số phần tử của file --> tìm được vị trí k trong file --> fseek và fwrite để ghi lại data tại vị trí cần thay thế 


int taoTepMau(const char *tenTep) {
    // danh sách 
    const int danhSach[] = {10, 20, 30, 40, 50, 60};

    // tìm ra số lượng phần tử : n --> file này có bao nhiêu phần tử 
    // sizeof(danhSach) --> size của tổng / sizeof(danhSach[0]) --> size 1 phần tử 
    // --> có bao nhiêu phần tử trong mảng 
    const size_t n = sizeof(danhSach) / sizeof(danhSach[0]);

    FILE *tep = fopen(tenTep, "wb"); // wb --> write binary (mode ghi của file nhị phân)
    if (tep == NULL) {
        return 0;
    }
    // ghi vào trong tệp songuyen.dat lấy data từ danhSach, size của 1 phần tử là int và ghi n phần tử 
    // fwrite(danhSach, sizeof(int), n, tep) 
    // fwrite(danhSach, sizeof(int), n, tep) == n // fwrite trả về số lần mà nó ghi --> n --> thì mới là đúng  
        // so sánh == trả về 1 nếu đúng và trả về  0 nếu sai 

   // file nhị phân 1 phần tử kích cỡ bao nhiêu thì:  tổng dung lượng = size (1 phần tử) * n --> chia dư của tổng dung lượng / 1 phần từ là 0 
    int thanhCong = (fwrite(danhSach, sizeof(int), n, tep) == n);

    // fclose(tep) == 0 && thanhCong  --> đóng tệp đi --> có đóng được không nếu đóng được và thành công 

    
    // return 1 chỉ khi đóng được tệp mà không lôi và ghi được đủ n phần tử vào tệp 
    return (fclose(tep) == 0) && thanhCong;
}

/* 2. Ham dem so luong so nguyen hien co trong tep nhi phan */
// truyền file mà mình muốn đếm
long demSoPhanTu(FILE *tep) {
    // file seek --> tìm trong file --> tìm ở đâu, nhảy bao nhiêu bit và tìm từ vị trí nào 


    // fseek
    // tep: tìm ở đâu --> con trỏ file --> tìm từ địa chỉ nào trong ô nhớ: địa chỉ nhà mà m muốn tìm 
    // 0L số byte mà muốn dịch chuyển  (số dương thì nó sẽ tiền về sau số âm thì dịch về trước) 0 đứng yên tại mốc và nó là kiểu Long 
    // SEEK_END tínhtuwf cuối tệp, SEEK_SET --> tính từ đầu tệp (byte số 0), SEEK_CUR (vị trị hiện tại của con trỏ tệp) 
   // for chạy từng phần từ để in ra từng phần tử 1 
    //    1 2 3 4 5 5 6 
    if (fseek(tep, 0L, SEEK_END) != 0) {
        return -1;
    } // không cần đếm 
    // dịch chuyển 0 byte tính từ từ cuối tệp --> nhảy thằng con trỏ về cuối cùng của tệp --> đo dung lựng của tệp --> nếu như là 0 thì không cần thực hiện nữa 


    
    long soByte = ftell(tep); // tính dung lượng của tệp 10bit 

    // dung lượng file mà nó nhỏ hơn 0 --> lỗi
    // hoặc tổng dung lượng chia dư cho size int khác 0 thì cũng trả về  -1 --> đếm mà trả về -1 

    // dung lượng < 0 ít nhất thì nó phải là 0
    // soByte % (long)sizeof(int) != 0 --> có dư nghĩ là file lỗi --> không thể có chuyện là chia dư được 
    
    if (soByte < 0 || soByte % (long)sizeof(int) != 0) {
        return -1;
    }


    // đếm được số phần tử 
    return soByte / (long)sizeof(int);
}

/* 3. Ham in toan bo cac so nguyen trong tep ra man hinh de kiem tra */
void inNoiDungTep(FILE *tep) {
    int giaTri;

    // dùng hàm này để reset giá trị con trỏ về đầu 
    fseek(tep, 0L, SEEK_SET); // Dua con tro tep ve lai dau tep


    // chạy 1 vòng while --> khi vẫn còn fread được thì in ra giá trị  
    //fread(&giaTri, sizeof(int), 1, tep) == 1  --> fread(&giaTri, sizeof(int), 1, tep) và 1 
    while (fread(&giaTri, sizeof(int), 1, tep) == 1) {
        printf("%d ", giaTri);
    }
    printf("\n");

    //  1 2 23 3 4
    //
}

/* 4. Ham thay the phan tu thu k (1 <= k <= n) bang gia tri x */
int thayThePhanTuThuK(FILE *tep, long k, int x) {

    // trong file nhị phân nó là 010101010101010101010 không biết được vị trí ở đâu --> thì mình làm như nào 
    // vt 1: 0 + (1 - 1) * sizeof(1 phần tử)
    // vt 2: 0 + (2 - 1) * sizeof(1 phần tử)
    // vt 3: 0 + sizeof(1 phần tử) + sizeof(1 phần tử) = 0 + (3 -1) * sizeof(1 phần tử)
    // --> công thức  (k - 1) * sizeof(int)
    long viTriByte = (k - 1) * (long)sizeof(int);

    /* Nhay thang den vi tri byte cua phan tu thu k va ghi de gia tri x */
    
    //fseek(tep, viTriByte, SEEK_SET) // nhảy đến phần từ ở vị trí viTriByte 
     //10 20 30 40 50 60 
    // ghi đè lại giá trị tại vị trí đó 
    return (fseek(tep, viTriByte, SEEK_SET) == 0) &&
           (fwrite(&x, sizeof(int), 1, tep) == 1);
}

int main(void) {
    const char *tenTep = "songuyen.dat"; // khai báo tệp 
    long k;
    int x;

    /* Buoc 1: Tao file nhi phan mau */
    if (!taoTepMau(tenTep)) {
        fprintf(stderr, "Khong tao duoc tep %s.\n", tenTep);
        return 1;
    }

    /* Buoc 2: Mo tep o che do "r+b" (vua doc vua ghi nhi phan, giu nguyen du lieu cu) */
    // read binary đọc nhị phân 
    FILE *tep = fopen(tenTep, "r+b");
    if (tep == NULL) {
        fprintf(stderr, "Khong mo duoc tep %s.\n", tenTep);
        return 1;
    }

    /* Buoc 3: Dem so phan tu n va in day so ban dau */
    long n = demSoPhanTu(tep);
    if (n <= 0) {
        fprintf(stderr, "Tep rong hoac dinh dang khong hop le.\n");
        fclose(tep);
        return 1;
    }

    printf("Tep %s co %ld phan tu.\n", tenTep, n);
    printf("Noi dung ban dau: ");
    inNoiDungTep(tep);

    /* Buoc 4: Nhap vi tri k va gia tri moi x tu ban phim */
    printf("Nhap vi tri k can thay the (1 <= k <= %ld): ", n);
    if (scanf("%ld", &k) != 1 || k < 1 || k > n) {
        fprintf(stderr, "Vi tri k khong hop le!\n");
        fclose(tep);
        return 1;
    }

    // 2 và giá trị muốn thay đổi là 99 
    printf("Nhap gia tri moi x: ");
    if (scanf("%d", &x) != 1) {
        fprintf(stderr, "Gia tri x khong hop le!\n");
        fclose(tep);
        return 1;
    }

    /* Buoc 5: Thay the va in lai noi dung tep de kiem chung */
    if (!thayThePhanTuThuK(tep, k, x)) {
        fprintf(stderr, "Loi khi cap nhat phan tu thu %ld.\n", k);
        fclose(tep);
        return 1;
    }

    printf("Noi dung sau khi sua: ");
    inNoiDungTep(tep);

    fclose(tep);
    return 0;
}