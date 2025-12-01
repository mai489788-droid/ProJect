#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Product {
    char productId[10];
    char name[50];
    char unit[10];
    int qty;
    int status;
};

struct Transaction {
    char transId[20];
    char productId[10];
    char type[5];
    int amount;
    char date[15];
};

struct Product productList[100] = {
    {"P001", "Banh Mi", "Cai", 50, 1},
    {"P002", "Nuoc Ngot", "Chai", 20, 1},
    {"P003", "My Tom", "Goi", 100, 1}
};

int productCount = 3;

struct Transaction transactionList[500];
int transactionCount = 0;

int containsDigit(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        if (str[i] >= '0' && str[i] <= '9') return 1;
    }
    return 0;
}

void toLowerCase(char *dest, const char *src) {
    int len = strlen(src);
    for (int i = 0; i < len; i++) {
        if (src[i] >= 'A' && src[i] <= 'Z') {
            dest[i] = src[i] + 32;
        } else {
            dest[i] = src[i];
        }
    }
    dest[len] = '\0';
}

void f01_AddProduct() {
    if (productCount >= 100) {
        printf("Kho hang da day!\n");
        return;
    }

    struct Product p;
    char numStr[50]; 

    sprintf(p.productId, "P%03d", productCount + 1);
    printf("\n--- THEM MOI (Ma: %s) ---\n", p.productId);

    while (1) {
        printf("Nhap Ten san pham: ");
        fgets(p.name, sizeof(p.name), stdin);
        p.name[strcspn(p.name, "\n")] = '\0';

        if (strlen(p.name) == 0) {
            printf("=> LOI: Ten khong duoc de trong!\n");
        } else if (p.name[0] == ' ') {
            printf("=> LOI: Ten khong duoc bat dau bang dau cach!\n");
        } else {
            break;
        }
    }

    while (1) {
        printf("Nhap Don vi tinh: ");
        fgets(p.unit, sizeof(p.unit), stdin);
        p.unit[strcspn(p.unit, "\n")] = '\0';

        if (strlen(p.unit) == 0) {
            printf("=> LOI: Don vi khong duoc de trong!\n");
        } else if (p.unit[0] == ' ') {
            printf("=> LOI: Don vi khong duoc bat dau bang dau cach!\n");
        } else if (containsDigit(p.unit) == 1) {
            printf("=> LOI: Don vi tinh khong duoc chua so!\n");
        } else {
            break;
        }
    }

    while (1) {
        printf("Nhap So luong ton kho (>0): ");
        fgets(numStr, sizeof(numStr), stdin);
        numStr[strcspn(numStr, "\n")] = '\0';

        int temp = 0;
        int check = sscanf(numStr, "%d", &temp);

        if (check != 1) {
            printf("=> LOI: Vui long nhap so hop le!\n");
        } else if (temp <= 0) {
            printf("=> LOI: So luong phai > 0!\n");
        } else {
            p.qty = temp;
            break;
        }
    }

    p.status = 1;
    productList[productCount] = p;
    productCount++;
    printf("=> THEM THANH CONG!\n");
}

void f02_UpdateProduct() {
    char idSearch[10];
    char numStr[50];

    printf("\n--- CAP NHAT THONG TIN ---\n");

    while (1) {
        printf("Nhap Ma SP muon sua: ");
        fgets(idSearch, sizeof(idSearch), stdin);
        idSearch[strcspn(idSearch, "\n")] = '\0';

        if (strlen(idSearch) == 0) {
            printf("=> LOI: Ma san pham khong duoc de trong!\n");
        } else if (idSearch[0] == ' ') {
            printf("=> LOI: Ma san pham khong duoc bat dau bang dau cach!\n");
        } else {
            break;
        }
    }

    int foundIndex = -1;
    for (int i = 0; i < productCount; i++) {
        if (strcmp(productList[i].productId, idSearch) == 0) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1) {
        printf("Loi: Khong tim thay ma san pham nay!\n");
    } else {
        printf("Dang sua thong tin cho san pham: %s\n", productList[foundIndex].name);

        while (1) {
            printf("Nhap Ten moi: ");
            fgets(productList[foundIndex].name, 50, stdin);
            productList[foundIndex].name[strcspn(productList[foundIndex].name, "\n")] = '\0';

            if (strlen(productList[foundIndex].name) == 0) {
                printf("=> LOI: Ten khong duoc de trong!\n");
            } else if (productList[foundIndex].name[0] == ' ') {
                printf("=> LOI: Ten khong duoc bat dau bang dau cach!\n");
            } else {
                break;
            }
        }

        while (1) {
            printf("Nhap Don vi moi: ");
            fgets(productList[foundIndex].unit, 10, stdin);
            productList[foundIndex].unit[strcspn(productList[foundIndex].unit, "\n")] = '\0';

            if (strlen(productList[foundIndex].unit) == 0) {
                printf("=> LOI: Don vi khong duoc de trong!\n");
            } else if (productList[foundIndex].unit[0] == ' ') {
                printf("=> LOI: Don vi khong duoc bat dau bang dau cach!\n");
            } else if (containsDigit(productList[foundIndex].unit) == 1) {
                printf("=> LOI: Don vi tinh khong duoc chua so!\n");
            } else {
                break;
            }
        }

        while (1) {
            printf("Nhap So luong moi (>=0): ");
            fgets(numStr, sizeof(numStr), stdin);
            numStr[strcspn(numStr, "\n")] = '\0';

            int temp = 0;
            int check = sscanf(numStr, "%d", &temp);

            if (check != 1) {
                printf("=> LOI: Vui long nhap so hop le!\n");
            } else if (temp < 0) {
                printf("=> LOI: So luong phai >= 0!\n");
            } else {
                productList[foundIndex].qty = temp;
                break;
            }
        }
        printf("=> CAP NHAT XONG!\n");
    }
}

void f03_SoftDelete() {
    char idSearch[10];
    printf("\n--- XOA MEM (KHOA SP) ---\n");

    while (1) {
        printf("Nhap Ma SP can xoa: ");
        fgets(idSearch, sizeof(idSearch), stdin);
        idSearch[strcspn(idSearch, "\n")] = '\0';

        if (strlen(idSearch) == 0) {
            printf("=> LOI: Ma san pham khong duoc de trong!\n");
        } else if (idSearch[0] == ' ') {
            printf("=> LOI: Ma san pham khong duoc bat dau bang dau cach!\n");
        } else {
            break;
        }
    }

    int foundIndex = -1;
    for (int i = 0; i < productCount; i++) {
        if (strcmp(productList[i].productId, idSearch) == 0) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1) {
        printf("Loi: Khong tim thay ma san pham nay!\n");
    } else {
        if (productList[foundIndex].status == 0) {
            printf("Thong bao: San pham nay da bi khoa truoc do roi!\n");
        } else {
            productList[foundIndex].status = 0;
            printf("=> THANH CONG! Da khoa san pham '%s'.\n", productList[foundIndex].name);
        }
    }
}

void f04_SearchProduct() {
    char keyword[50];
    char keywordLower[50];
    char nameLower[50];
    char idLower[20];

    printf("\n--- TIM KIEM SAN PHAM ---\n");

    while (1) {
        printf("Nhap ID hoac Ten can tim: ");
        fgets(keyword, sizeof(keyword), stdin);
        keyword[strcspn(keyword, "\n")] = '\0';

        if (strlen(keyword) == 0) {
            printf("=> LOI: Tu khoa khong duoc de trong!\n");
        } else if (keyword[0] == ' ') {
            printf("=> LOI: Tu khoa khong duoc bat dau bang dau cach!\n");
        } else {
            break;
        }
    }

    toLowerCase(keywordLower, keyword);

    printf("\nKET QUA TIM KIEM:\n");
    printf("%-10s %-20s %-10s %-10s %-15s\n", "MA SP", "TEN SP", "DON VI", "SL", "TRANG THAI");
    printf("---------------------------------------------------------------------\n");

    int countFound = 0;
    for (int i = 0; i < productCount; i++) {
        toLowerCase(nameLower, productList[i].name);
        toLowerCase(idLower, productList[i].productId);

        if (strstr(nameLower, keywordLower) != NULL || strstr(idLower, keywordLower) != NULL) {
            char statusStr[20];
            if (productList[i].status == 1) strcpy(statusStr, "Dang ban");
            else strcpy(statusStr, "Ngung ban");

            printf("%-10s %-20s %-10s %-10d %-15s\n", 
                   productList[i].productId, 
                   productList[i].name, 
                   productList[i].unit, 
                   productList[i].qty, 
                   statusStr);
            countFound++;
        }
    }

    if (countFound == 0) printf("Khong tim thay ket qua nao!\n");
}

void f05_HienThiDanhSach() {
    if (productCount == 0) {
        printf("\nKho hang dang trong!\n");
        return;
    }

    int trangHienTai = 1;
    int soLuongMoiTrang = 3;
    int tongSoTrang;

    if (productCount % soLuongMoiTrang == 0) {
        tongSoTrang = productCount / soLuongMoiTrang;
    } else {
        tongSoTrang = (productCount / soLuongMoiTrang) + 1;
    }

    char luaChon[10];

    while (1) {
        int batDau = (trangHienTai - 1) * soLuongMoiTrang;
        int ketThuc = batDau + soLuongMoiTrang;
        if (ketThuc > productCount) {
            ketThuc = productCount;
        }

        printf("\n=== DANH SACH HANG HOA (Trang %d / %d) ===\n", trangHienTai, tongSoTrang);
        printf("%-10s %-20s %-10s %-10s %-15s\n", "MA SP", "TEN SP", "DON VI", "SL", "TRANG THAI");
        printf("---------------------------------------------------------------------\n");

        for (int i = batDau; i < ketThuc; i++) {
            char trangThai[20];
            if (productList[i].status == 1) {
                strcpy(trangThai, "Dang ban");
            } else {
                strcpy(trangThai, "Ngung ban");
            }

            printf("%-10s %-20s %-10s %-10d %-15s\n", 
                   productList[i].productId, 
                   productList[i].name, 
                   productList[i].unit, 
                   productList[i].qty, 
                   trangThai);
        }

        printf("---------------------------------------------------------------------\n");
        printf("Dieu khien: [n] Trang sau | [p] Trang truoc | [0] Thoat\n");

        while (1) {
            printf("Nhap lua chon: ");
            fgets(luaChon, sizeof(luaChon), stdin);
            luaChon[strcspn(luaChon, "\n")] = '\0';

            if (strlen(luaChon) == 0 || luaChon[0] == ' ') {
                printf("=> LOI: Lua chon khong hop le!\n");
            } else {
                break;
            }
        }

        if (strcmp(luaChon, "n") == 0 || strcmp(luaChon, "N") == 0) {
            if (trangHienTai < tongSoTrang) trangHienTai++;
            else printf("=> Day la trang cuoi cung roi!\n");
        } 
        else if (strcmp(luaChon, "p") == 0 || strcmp(luaChon, "P") == 0) {
            if (trangHienTai > 1) trangHienTai--;
            else printf("=> Day la trang dau tien roi!\n");
        } 
        else if (strcmp(luaChon, "0") == 0) {
            break;
        }
        else {
            printf("Loi: Lua chon khong hop le!\n");
        }
    }
}

void f06_SapXep() {
    if (productCount == 0) {
        printf("\nKho hang trong!\n");
        return;
    }

    int kieuSapXep;
    char numStr[50];

    printf("\n--- CHON KIEU SAP XEP ---\n");
    printf("1. Sap xep theo TEN (A-Z)\n");
    printf("2. Sap xep theo SO LUONG (Tang dan)\n");

    while (1) {
        printf("Chon (1 hoac 2): ");
        fgets(numStr, sizeof(numStr), stdin);
        numStr[strcspn(numStr, "\n")] = '\0';

        int check = sscanf(numStr, "%d", &kieuSapXep);
        if (check != 1) {
            printf("=> LOI: Vui long nhap so!\n");
        } else if (kieuSapXep != 1 && kieuSapXep != 2) {
            printf("=> LOI: Chi chon 1 hoac 2!\n");
        } else {
            break;
        }
    }

    for (int i = 0; i < productCount - 1; i++) {
        for (int j = i + 1; j < productCount; j++) {
            int canDoiCho = 0; 

            if (kieuSapXep == 1) {
                if (strcmp(productList[i].name, productList[j].name) > 0) canDoiCho = 1;
            } else if (kieuSapXep == 2) {
                if (productList[i].qty > productList[j].qty) canDoiCho = 1;
            }

            if (canDoiCho == 1) {
                struct Product tam = productList[i]; 
                productList[i] = productList[j];     
                productList[j] = tam;                
            }
        }
    }
    printf("=> DA SAP XEP XONG! Hay chon Hien thi (5) de xem.\n");
}

void f07_GiaoDich() {
    char id[10], kieu[10];
    char numStr[50];
    int sl;

    printf("\n=== GIAO DICH NHAP/XUAT ===\n");

    while (1) {
        printf("Nhap Ma SP giao dich: ");
        fgets(id, sizeof(id), stdin);
        id[strcspn(id, "\n")] = '\0';

        if (strlen(id) == 0) {
            printf("=> LOI: Ma san pham khong duoc de trong!\n");
        } else if (id[0] == ' ') {
            printf("=> LOI: Ma san pham khong duoc bat dau bang dau cach!\n");
        } else {
            break;
        }
    }

    int idx = -1;
    for (int i = 0; i < productCount; i++) {
        if (strcmp(productList[i].productId, id) == 0) {
            idx = i;
            break;
        }
    }

    if (idx == -1) {
        printf("Loi: Khong tim thay ma san pham!\n");
        return;
    }
    if (productList[idx].status == 0) {
        printf("Loi: San pham nay da Ngung ban!\n");
        return;
    }

    while (1) {
        printf("Loai giao dich (IN = Nhap, OUT = Xuat): ");
        fgets(kieu, sizeof(kieu), stdin);
        kieu[strcspn(kieu, "\n")] = '\0';

        if (strcmp(kieu, "IN") != 0 && strcmp(kieu, "OUT") != 0) {
            printf("=> LOI: Chi duoc nhap IN hoac OUT!\n");
        } else {
            break;
        }
    }

    while (1) {
        printf("Nhap so luong: ");
        fgets(numStr, sizeof(numStr), stdin);
        numStr[strcspn(numStr, "\n")] = '\0';

        int check = sscanf(numStr, "%d", &sl);

        if (check != 1) {
            printf("=> LOI: Vui long nhap so hop le!\n");
        } else if (sl <= 0) {
            printf("=> LOI: So luong phai > 0!\n");
        } else {
            break;
        }
    }

    if (strcmp(kieu, "IN") == 0) {
        productList[idx].qty += sl; 
        printf("=> NHAP HANG THANH CONG! Ton kho moi: %d\n", productList[idx].qty);
    } 
    else if (strcmp(kieu, "OUT") == 0) {
        if (sl > productList[idx].qty) {
            printf("Loi: So luong xuat (%d) lon hon so luong ton kho (%d)!\n", sl, productList[idx].qty);
            return;
        }
        productList[idx].qty -= sl; 
        printf("=> XUAT HANG THANH CONG! Ton kho con lai: %d\n", productList[idx].qty);
    } 

    struct Transaction t;
    sprintf(t.transId, "T%04d", transactionCount + 1); 
    strcpy(t.productId, id);
    strcpy(t.type, kieu);
    t.amount = sl;
    strcpy(t.date, "26/11/2025"); 

    transactionList[transactionCount] = t;
    transactionCount++;
}

void f08_XemLichSu() {
    char id[10];

    printf("\n=== XEM LICH SU GIAO DICH ===\n");

    while (1) {
        printf("Nhap Ma SP can xem: ");
        fgets(id, sizeof(id), stdin);
        id[strcspn(id, "\n")] = '\0';

        if (strlen(id) == 0) {
            printf("=> LOI: Ma san pham khong duoc de trong!\n");
        } else if (id[0] == ' ') {
            printf("=> LOI: Ma san pham khong duoc bat dau bang dau cach!\n");
        } else {
            break;
        }
    }

    printf("\nLich su cua san pham %s:\n", id);
    printf("%-10s %-10s %-10s %-15s\n", "MA GD", "LOAI", "SO LUONG", "NGAY");
    printf("----------------------------------------------\n");

    int found = 0;
    for (int i = 0; i < transactionCount; i++) {
        if (strcmp(transactionList[i].productId, id) == 0) {
            printf("%-10s %-10s %-10d %-15s\n",
                   transactionList[i].transId,
                   transactionList[i].type,
                   transactionList[i].amount,
                   transactionList[i].date);
            found++;
        }
    }

    if (found == 0) printf("Chua co giao dich nao phat sinh cho san pham nay.\n");
}

int main() {
    char choiceStr[10];
    int choice;

    while (1) {
        printf("\n\n||==========================================||\n");
        printf("||    HE THONG QUAN LY CUA HANG TIEN LOI    ||\n");
        printf("||==========================================||\n");
        printf("||      1.THEM HANG HOA MOI                 ||\n");
        printf("||      2.CAP NHAT THONG TIN HANG HOA       ||\n");
        printf("||      3. KHOA HANG HOA                    ||\n");
        printf("||      4.TIM KIEM HANG HOA                 ||\n");
        printf("||      5. HIEN THI DANH SACH HANG HOA      ||\n");
        printf("||      6. SAP XEP DANH SACH                ||\n");
        printf("||      7. GIAO DICH NHAP-XUAT              ||\n");
        printf("||      8. LICH SU GIAO DICH                ||\n");
        printf("||      0. THOAT CHUONG TRINH               ||\n");
        printf("||==========================================||\n");
        printf("-MOI BAN CHON CHUC NANG QUAN LY [ 0 ==> 8 ]: ");
        
        fgets(choiceStr, sizeof(choiceStr), stdin);
        choiceStr[strcspn(choiceStr, "\n")] = '\0';

        if (strlen(choiceStr) == 0) {
            printf("=> LOI: Khong duoc de trong!\n");
            continue;
        }
        if (choiceStr[0] == ' ') {
            printf("=> LOI: Khong duoc bat dau bang dau cach!\n");
            continue;
        }

        int check = sscanf(choiceStr, "%d", &choice);

        if (check == 0) { 
             printf("=> LOI: Vui long nhap SO hop le!\n");
             choice = -1;
        }

        switch (choice) {
            case 1: f01_AddProduct(); break;
            case 2: f02_UpdateProduct(); break;
            case 3: f03_SoftDelete(); break;
            case 4: f04_SearchProduct(); break;
            case 5: f05_HienThiDanhSach(); break;
            case 6: f06_SapXep(); break;
            case 7: f07_GiaoDich(); break;
            case 8: f08_XemLichSu(); break;
            case 0: printf("Tam biet!\n"); return 0;
            default: printf("Chuc nang khong hop le!\n");
        }
    }
    return 0;
}