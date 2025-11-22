#include <stdio.h>
#include <string.h>
#define MAX 100

struct Date {
    int day;
    int month;
    int year;
};

struct Order {
    char orderID[20];
    char customerName[50];
    struct Date orderDate;
    float totalAmount;
    char status[20];
};

void readLine(char *buffer, int size) {
    if (fgets(buffer, size, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0';
        if (!strchr(buffer, '\n')) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
        }
    } else {
        buffer[0] = '\0';
    }
}

struct Date inputDate() {
    struct Date d;
    printf("Nhap ngay dat hang (ngay thang nam): ");
    if (scanf("%d %d %d", &d.day, &d.month, &d.year) != 3) {
        while (getchar() != '\n');
        d.day = d.month = d.year = 0;
    }
    while (getchar() != '\n');
    return d;
}

int isDuplicateID(struct Order orders[], int n, const char *id) {
    int i;
    for (i = 0; i < n; i++) {
        if (strcmp(orders[i].orderID, id) == 0) {
            return 1;
        }
    }
    return 0;
}

void addOrder(struct Order orders[], int *n) {
    if (*n >= MAX) {
        printf("Danh sach da day!\n");
        return;
    }

    char tempID[20];
    printf("Nhap ma don hang: ");
    readLine(tempID, sizeof(tempID));

    if (isDuplicateID(orders, *n, tempID)) {
        printf("Ma don hang da ton tai!\n");
        return;
    }

    strcpy(orders[*n].orderID, tempID);

    printf("Nhap ten khach hang: ");
    readLine(orders[*n].customerName, sizeof(orders[*n].customerName));

    orders[*n].orderDate = inputDate();

    printf("Nhap tong tien: ");
    if (scanf("%f", &orders[*n].totalAmount) != 1) {
        while (getchar() != '\n');
        orders[*n].totalAmount = 0.0f;
    }
    while (getchar() != '\n');

    printf("Nhap trang thai (Dang xu ly / Da giao / Huy): ");
    readLine(orders[*n].status, sizeof(orders[*n].status));

    (*n)++;
    printf("Them don hang thanh cong!\n");
}

void showOrders(struct Order orders[], int n) {
    if (n == 0) {
        printf("Danh sach don hang rong!\n");
        return;
    }

    int i;
    for (i = 0; i < n; i++) {
        printf("\nDon hang %d:\n", i + 1);
        printf("Ma: %s\n", orders[i].orderID);
        printf("Khach hang: %s\n", orders[i].customerName);
        printf("Ngay dat: %02d/%02d/%04d\n", orders[i].orderDate.day, orders[i].orderDate.month, orders[i].orderDate.year);
        printf("Tong tien: %.2f\n", orders[i].totalAmount);
        printf("Trang thai: %s\n", orders[i].status);
    }
}

void updateStatus(struct Order orders[], int n) {
    if (n == 0) {
        printf("Danh sach rong!\n");
        return;
    }

    char id[20];
    printf("Nhap ma don hang can cap nhat: ");
    readLine(id, sizeof(id));

    int i;
    for (i = 0; i < n; i++) {
        if (strcmp(orders[i].orderID, id) == 0) {
            printf("Nhap trang thai moi: ");
            readLine(orders[i].status, sizeof(orders[i].status));
            printf("Cap nhat thanh cong!\n");
            return;
        }
    }
    printf("Khong tim thay don hang!\n");
}

void deleteOrder(struct Order orders[], int *n) {
    if (*n == 0) {
        printf("Danh sach rong!\n");
        return;
    }

    char id[20];
    printf("Nhap ma don hang can xoa: ");
    readLine(id, sizeof(id));

    int i, j;

    for (i = 0; i < *n; i++) {
        if (strcmp(orders[i].orderID, id) == 0) {
            printf("Ban co chac muon xoa don hang %s? (y/n): ", id);
            char confirm;
            scanf(" %c", &confirm);
            while (getchar() != '\n');

            if (confirm != 'y' && confirm != 'Y') {
                printf("Huy thao tac xoa.\n");
                return;
            }

            for (j = i; j < *n - 1; j++) {
                orders[j] = orders[j + 1];
            }

            (*n)--;
            printf("Xoa thanh cong!\n");
            return;
        }
    }

    printf("Khong tim thay don hang!\n");
}

void sortOrders(struct Order orders[], int n) {
    if (n < 2) {
        printf("Khong du du lieu de sap xep!\n");
        return;
    }

    int opt;
    printf("1. Tang dan\n2. Giam dan\nChon cach sap xep: ");
    if (scanf("%d", &opt) != 1) {
        while (getchar() != '\n');
        printf("Lua chon khong hop le.\n");
        return;
    }
    while (getchar() != '\n');

    int i, j;
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if ((opt == 1 && orders[i].totalAmount > orders[j].totalAmount) ||
                (opt == 2 && orders[i].totalAmount < orders[j].totalAmount)) {
                struct Order tmp = orders[i];
                orders[i] = orders[j];
                orders[j] = tmp;
            }
        }
    }

    printf("Sap xep thanh cong!\n");
}

void findOrder(struct Order orders[], int n) {
    if (n == 0) {
        printf("Danh sach rong!\n");
        return;
    }

    char id[20];
    printf("Nhap ma don hang can tim: ");
    readLine(id, sizeof(id));

    int i;
    for (i = 0; i < n; i++) {
        if (strcmp(orders[i].orderID, id) == 0) {
            printf("\n--- Ket qua ---\n");
            printf("Ma: %s\n", orders[i].orderID);
            printf("Khach hang: %s\n", orders[i].customerName);
            printf("Ngay dat: %02d/%02d/%04d\n", orders[i].orderDate.day, orders[i].orderDate.month, orders[i].orderDate.year);
            printf("Tong tien: %.2f\n", orders[i].totalAmount);
            printf("Trang thai: %s\n", orders[i].status);
            return;
        }
    }

    printf("Khong tim thay don hang!\n");
}

int main() {
    struct Order orders[MAX];
    int n = 0;
    int choice;

    do {
        printf("\n========== MENU ==========\n");
        printf("1. Nhap don hang\n");
        printf("2. Hien thi don hang\n");
        printf("3. Cap nhat trang thai\n");
        printf("4. Xoa don hang\n");
        printf("5. Sap xep theo tong tien\n");
        printf("6. Tim kiem don hang\n");
        printf("7. Thoat\n");
        printf("Nhap lua chon: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Lua chon khong hop le.\n");
            continue;
        }
        while (getchar() != '\n');

        switch (choice) {
            case 1: addOrder(orders, &n); break;
            case 2: showOrders(orders, n); break;
            case 3: updateStatus(orders, n); break;
            case 4: deleteOrder(orders, &n); break;
            case 5: sortOrders(orders, n); break;
            case 6: findOrder(orders, n); break;
            case 7: printf("Thoat chuong trinh!\n"); break;
            default: printf("Lua chon khong hop le!\n");
        }
    } while (choice != 7);

    return 0;
}

