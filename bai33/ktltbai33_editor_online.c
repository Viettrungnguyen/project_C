
//Bài 33(ktltbai33.cpp): Cho tệp văn bản "daysonguyen.txt" chứa dãy số nguyên có n phần tử. 
    //Đọc dãy số nguyên từ tệp vào mảng động. 
    //Tìm phần tử có giá trị bằng x. 
    //Y/c viết hàm: 
//(1) Hàm nhận vào qua đối số mảng chứa dãy số và x, trả về vị trí phần tử nếu tìm thấy và trả về 0 nếu không tìm thấy phần tử bằng x; 
//(2) Hàm đưa dãy số ra màn hình;
//(3) Hàm đọc dãy số từ tệp vào mảng động, gửi kết quả ra ngoài qua đối số.

// cho sẵn tệp thường txt có n phẩn tử 
// -->  đọc dãy số nguyên --> cho vào mảng động --> malloc 
// viết 1 hàm nhập từ bàn phím phần tử x sau đó tìm kiếm trong mảng động vừa đọc được từ file, trả về vị trí nếu tìm thấy, và 0 nếu không tìm thấy
// hàm đưa ra màn hình dãy số



/* Bai 33 - Dan toan bo ma vao trinh bien dich C online va bam Run. */
#include <stdio.h>
#include <stdlib.h>

/* Ham bo tro: Tao tep mau daysonguyen.txt de chay tren editor online */
int taoTepMau(const char *tenTep) {
    FILE *tep = fopen(tenTep, "w");
    if (tep == NULL) {
        return 0;
    }

    fprintf(tep, "8\n"); // cái này có cũng được không có thì mình sẽ tìm hướng để đọc
    // 8
    // 15 -4 23 8 42 8 19 7 --> nếu không có thì bọn e thử nghĩ xem mình sẽ đọc như nào --> có 1 bài dùng while đọc từ từ từng số 
    fprintf(tep, "15 -4 23 8 42 8 19 7\n");
    return fclose(tep) == 0;
}

/* (3) Ham doc day so tu tep vao mang dong, gui ket qua ra ngoai qua doi so */
int docDaySo(const char *tenTep, int **a, int *n) {
    FILE *tep = fopen(tenTep, "r"); // đọc tệp 
    if (tep == NULL) {
        return 0;
    }


    // scan số lượng phần tử và lưu vào thằng n 
    if (fscanf(tep, "%d", n) != 1 || *n <= 0) {
        fclose(tep);
        return 0;
    }

    // mảng tạm 
    int *mang = (int *)malloc((size_t)(*n) * sizeof(int)); // cấp phát động 
    if (mang == NULL) {
        fclose(tep);
        return 0;
    }


    // scan từng phần tử và lưu vào mang 
    for (int i = 0; i < *n; i++) {
        if (fscanf(tep, "%d", &mang[i]) != 1) {
            free(mang);
            fclose(tep);
            return 0;
        }
    }

    fclose(tep);
    *a = mang; // Gui dia chi mang dong ra ngoai qua doi so
    return 1;
}

/* (2) Ham dua day so ra man hinh */
void xuatDaySo(const int *a, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d", a[i]);
        if (i < n - 1) {
            printf(" ");
        }
    }
    printf("\n");
}

/* (1) Ham tim phan tu bang x: tra ve vi tri (1..n) neu thay, tra ve 0 neu khong thay */
int timViTri(const int *a, int n, int x) {
    for (int i = n - 1; i >= 0; i--) {
        if (a[i] == x) {
            return i + 1; // Tra ve vi tri tinh tu 1
        }
    }
    return 0; // Khong tim thay ko tìm thấy hoặc là theo đề bài 
}

int main(void) {
    const char *tenTep = "daysonguyen.txt";
    int *a = NULL;
    int n = 0;
    int x;

    /* Tao tep mau de test tren trinh bien dich online */
    if (!taoTepMau(tenTep)) {
        fprintf(stderr, "Khong tao duoc tep mau %s.\n", tenTep);
        return 1;
    }

    /* Goi ham (3) de doc du lieu tu tep vao mang dong */
    if (!docDaySo(tenTep, &a, &n)) {
        fprintf(stderr, "Loi doc tep %s hoac cap phat bo nho.\n", tenTep);
        return 1;
    }

    /* Goi ham (2) de in day so ra man hinh */
    printf("Day so doc tu tep %s (%d phan tu): ", tenTep, n);
    xuatDaySo(a, n);

    /* Nhap gia tri x can tim */
    printf("Nhap gia tri x can tim: ");
    if (scanf("%d", &x) != 1) {
        fprintf(stderr, "Gia tri x khong hop le.\n");
        free(a); // do là ko cần mảng a nữa 
        return 1;
    }

    /* Goi ham (1) de tim kiem va in ket qua */
    int viTri = timViTri(a, n, x);
    if (viTri != 0) {
        printf("Tim thay phan tu %d tai vi tri thu %d (chi so mang a[%d]).\n", x, viTri, viTri - 1);
    } else {
        printf("Khong tim thay phan tu co gia tri bang %d trong day.\n", x);
    }

    /* Giai phong bo nho dong truoc khi ket thuc */
    free(a);
    return 0;
}