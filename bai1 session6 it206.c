#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX 100
#define ID_LEN 10
#define NAME_LEN 50
#define UNIT_LEN 10

typedef struct {
    char productId[ID_LEN];
    char name[NAME_LEN];
    char unit[UNIT_LEN];
    int qty;
    int status; // 1: con su dung, 0: het han
} Product;

Product listproduct[MAX] = {
    {"P001", "Sua Hop Vinamilk", "Hop", 120, 1},
    {"P002", "Mi Tom Hao Hao", "Hop", 350, 1},
    {"P003", "Gao Thom ST25", "Kg", 80, 0},
};
int size = 3;

/* --------------------- Cac ham tien ich --------------------- */
void removeNewline(char str[]) {
    str[strcspn(str, "\n")] = '\0';
}

void trimTrailingSpaces(char str[]) {
    int len = strlen(str);
    while (len > 0 && isspace(str[len - 1])) {
        str[--len] = '\0';
    }
}

/* Nhap chuoi voi kiem tra rong */
bool inputString(const char* prompt, char* buffer, size_t bufferSize) {
    printf("%s", prompt);
    if (!fgets(buffer, bufferSize, stdin)) return false;
    removeNewline(buffer);
    trimTrailingSpaces(buffer);
    return strlen(buffer) > 0;
}

/* Nhap so nguyen >= 0 */
bool inputNonNegativeInt(const char* prompt, int* value) {
    char line[20];
    printf("%s", prompt);
    if (!fgets(line, sizeof(line), stdin)) return false;
    return sscanf(line, "%d", value) == 1 && *value >= 0;
}

/* Nhap trang thai 0 hoac 1 */
bool inputStatus(const char* prompt, int* status) {
    char line[10];
    int temp;
    printf("%s", prompt);
    if (!fgets(line, sizeof(line), stdin)) return false;
    if (sscanf(line, "%d", &temp) != 1 || (temp != 0 && temp != 1)) {
        return false;
    }
    *status = temp;
    return true;
}

/* Kiem tra ten chi chua chu cai va khoang trang */
bool isValidName(const char* str) {
    for (int i = 0; str[i]; i++) {
        if (!isalpha(str[i]) && str[i] != ' ') return false;
    }
    return true;
}

/* Kiem tra don vi chi chua chu cai */
bool isAlphaOnly(const char* str) {
    for (int i = 0; str[i]; i++) {
        if (!isalpha(str[i])) return false;
    }
    return true;
}

/* Tim chi so theo ma san pham, tra ve -1 neu khong tim thay */
int findIndexById(const char* id) {
    for (int i = 0; i < size; i++) {
        if (strcmp(listproduct[i].productId, id) == 0) return i;
    }
    return -1;
}

/* --------------------- Cac chuc nang chinh --------------------- */
void insertProduct() {
    if (size >= MAX) {
        printf("Danh sach da day, khong the them!\n");
        return;
    }

    Product newProd;

    // Nhap ma san pham (phai duy nhat)
    while (true) {
        if (!inputString("Nhap ma san pham (Pxxx): ", newProd.productId, sizeof(newProd.productId))) {
            printf("Ma san pham khong duoc de trong!\n");
            continue;
        }
        if (findIndexById(newProd.productId) != -1) {
            printf("Ma san pham da ton tai, vui long nhap lai!\n");
            continue;
        }
        break;
    }

    // Nhap ten san pham
    while (true) {
        if (!inputString("Nhap ten san pham: ", newProd.name, sizeof(newProd.name)) ||
            !isValidName(newProd.name)) {
            printf("Ten chi duoc chua chu cai va khoang trang!\n");
            continue;
        }
        break;
    }

    // Nhap don vi
    while (true) {
        if (!inputString("Nhap don vi (cai/hop/kg): ", newProd.unit, sizeof(newProd.unit)) ||
            !isAlphaOnly(newProd.unit)) {
            printf("Don vi chi duoc chua chu cai!\n");
            continue;
        }
        break;
    }

    // Nhap so luong
    while (!inputNonNegativeInt("Nhap so luong ton kho: ", &newProd.qty)) {
        printf("So luong phai la so nguyen >= 0!\n");
    }

    // Nhap trang thai
    while (!inputStatus("Nhap trang thai (1 = con su dung, 0 = het han): ", &newProd.status)) {
        printf("Trang thai chi duoc la 0 hoac 1!\n");
    }

    listproduct[size++] = newProd;
    printf("Them san pham thanh cong!\n");
}

void editProduct() {
    char id[ID_LEN];
    int idx;

    while (true) {
        if (!inputString("Nhap ma san pham can cap nhat: ", id, sizeof(id))) continue;
        idx = findIndexById(id);
        if (idx == -1) {
            printf("Khong tim thay san pham voi ma [%s]!\n", id);
            continue;
        }

        printf("--- Cap nhat thong tin san pham %s ---\n", id);

        // Ten moi
        while (true) {
            if (!inputString("Nhap ten moi: ", listproduct[idx].name, sizeof(listproduct[idx].name)) ||
                !isValidName(listproduct[idx].name)) {
                printf("Ten chi duoc chua chu cai va khoang trang!\n");
                continue;
            }
            break;
        }

        // Don vi moi
        while (true) {
            if (!inputString("Nhap don vi moi: ", listproduct[idx].unit, sizeof(listproduct[idx].unit)) ||
                !isAlphaOnly(listproduct[idx].unit)) {
                printf("Don vi chi duoc chua chu cai!\n");
                continue;
            }
            break;
        }

        // So luong moi
        while (!inputNonNegativeInt("Nhap so luong moi: ", &listproduct[idx].qty)) {
            printf("So luong phai la so nguyen >= 0!\n");
        }

        // Trang thai moi
        while (!inputStatus("Nhap trang thai moi (1/0): ", &listproduct[idx].status)) {
            printf("Trang thai chi duoc la 0 hoac 1!\n");
        }

        printf("Cap nhat san pham %s thanh cong!\n", id);
        return;
    }
}

void changeStatus() {
    char id[ID_LEN];
    int idx;

    while (true) {
        if (!inputString("Nhap ma san pham can thay doi trang thai: ", id, sizeof(id))) continue;
        idx = findIndexById(id);
        if (idx == -1) {
            printf("Khong tim thay san pham voi ma [%s]!\n", id);
            continue;
        }

        printf("Trang thai hien tai: %s\n",
               listproduct[idx].status ? "Con su dung" : "Het han");

        int newStatus;
        while (!inputStatus("Nhap trang thai moi (1 = con su dung, 0 = het han): ", &newStatus)) {
            printf("Trang thai chi duoc la 0 hoac 1!\n");
        }

        if (listproduct[idx].status == newStatus) {
            printf("Trang thai khong thay doi.\n");
        } else if (listproduct[idx].status == 0 && newStatus == 1) {
            printf("Khong the chuyen tu 'het han' sang 'con su dung'!\n");
        } else {
            listproduct[idx].status = 0;
            printf("Da cap nhat trang thai san pham %s thanh 'het han'.\n", id);
        }
        return;
    }
}

void findProduct() {
    char id[ID_LEN];
    int idx;

    while (true) {
        if (!inputString("Nhap ma san pham can tra cuu: ", id, sizeof(id))) continue;
        idx = findIndexById(id);
        if (idx == -1) {
            printf("Khong tim thay san pham voi ma [%s]!\n", id);
            continue;
        }

        Product* p = &listproduct[idx];
        printf("\n=== Thong tin san pham ===\n");
        printf("Ma SP     : %s\n", p->productId);
        printf("Ten SP    : %s\n", p->name);
        printf("Don vi    : %s\n", p->unit);
        printf("So luong  : %d\n", p->qty);
        printf("Trang thai: %s\n", p->status ? "Con su dung" : "Het han");
        return;
    }
}

/* --------------------- Chuong trinh chinh --------------------- */
int main() {
    while (true) {
        printf("\n+------------------------- MENU -------------------------+\n");
        printf("| 1. Them san pham moi                                  |\n");
        printf("| 2. Cap nhat thong tin san pham                        |\n");
        printf("| 3. Quan ly trang thai san pham (khoa)                  |\n");
        printf("| 4. Tra cuu san pham theo ma                           |\n");
        printf("| 5. Danh sach (phan trang)                             |\n");
        printf("| 6. Sap xep danh sach san pham                         |\n");
        printf("| 7. Giao dich xuat/nhap hang hoa                       |\n");
        printf("| 8. Lich su xuat/nhap                                  |\n");
        printf("| 9. Thoat chuong trinh                                 |\n");
        printf("+-------------------------------------------------------+\n");

        int choice;
        if (!inputNonNegativeInt("Chon chuc nang (1-9): ", &choice) || choice < 1 || choice > 9) {
            printf("Lua chon khong hop le. Vui long nhap lai!\n");
            continue;
        }

        switch (choice) {
            case 1: insertProduct(); break;
            case 2: editProduct(); break;
            case 3: changeStatus(); break;
            case 4: findProduct(); break;
            case 5:
            case 6:
            case 7:
            case 8:
                printf("Chuc nang nay chua duoc phat trien.\n");
                break;
            case 9:
                printf("Cam on ban da su dung chuong trinh!\n");
                return 0;
        }
    }
    return 0;
}
