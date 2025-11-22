#include <stdio.h>
#include <string.h>

#define MAX 100

struct Contact {
    char name[50];
    char phoneNumber[15];
    char email[50];
};

void addContact(struct Contact list[], int *n) {
    if (*n >= MAX) {
        printf("Danh sach da day!\n");
        return;
    }

    getchar();

    printf("Nhap ten: ");
    fgets(list[*n].name, sizeof(list[*n].name), stdin);
    list[*n].name[strcspn(list[*n].name, "\n")] = '\0';

    printf("Nhap so dien thoai: ");
    fgets(list[*n].phoneNumber, sizeof(list[*n].phoneNumber), stdin);
    list[*n].phoneNumber[strcspn(list[*n].phoneNumber, "\n")] = '\0';

    printf("Nhap email: ");
    fgets(list[*n].email, sizeof(list[*n].email), stdin);
    list[*n].email[strcspn(list[*n].email, "\n")] = '\0';

    (*n)++;
    printf("Them lien he thanh cong!\n");
}

void displayContacts(struct Contact list[], int n) {
    if (n == 0) {
        printf("Danh sach rong!\n");
        return;
    }

    printf("\n===== DANH SACH LIEN HE =====\n");
    for (int i = 0; i < n; i++) {
        printf("Lien he %d:\n", i + 1);
        printf("Ten: %s\n", list[i].name);
        printf("SDT: %s\n", list[i].phoneNumber);
        printf("Email: %s\n\n", list[i].email);
    }
}

void searchByName(struct Contact list[], int n) {
    getchar();
    char nameSearch[50];
    int found = 0;

    printf("Nhap ten can tim: ");
    fgets(nameSearch, sizeof(nameSearch), stdin);
    nameSearch[strcspn(nameSearch, "\n")] = '\0';

    printf("\n===== KET QUA TIM KIEM =====\n");
    for (int i = 0; i < n; i++) {
        if (strcmp(list[i].name, nameSearch) == 0) {
            printf("Ten: %s\n", list[i].name);
            printf("SDT: %s\n", list[i].phoneNumber);
            printf("Email: %s\n\n", list[i].email);
            found = 1;
        }
    }

    if (!found)
        printf("Khong tim thay lien he!\n");
}

void deleteContact(struct Contact list[], int *n) {
    getchar();
    char nameDel[50];
    int i, j, found = 0;

    printf("Nhap ten lien he can xoa: ");
    fgets(nameDel, sizeof(nameDel), stdin);
    nameDel[strcspn(nameDel, "\n")] = '\0';

    for (i = 0; i < *n; i++) {
        if (strcmp(list[i].name, nameDel) == 0) {
            found = 1;

            for (j = i; j < *n - 1; j++) {
                list[j] = list[j + 1];
            }

            (*n)--;
            printf("Xoa thanh cong!\n");
            return;
        }
    }

    if (!found)
        printf("Khong tim thay lien he can xoa!\n");
}

int main() {
    struct Contact list[MAX];
    int n = 0;
    int choice;

    do {
        printf("\n===== MENU =====\n");
        printf("1. Them lien he\n");
        printf("2. Hien thi tat ca lien he\n");
        printf("3. Tim kiem theo ten\n");
        printf("4. Xoa lien he theo ten\n");
        printf("5. Thoat\n");
        printf("Nhap lua chon: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addContact(list, &n);
                break;

            case 2:
                displayContacts(list, n);
                break;

            case 3:
                searchByName(list, n);
                break;

            case 4:
                deleteContact(list, &n);
                break;

            case 5:
                printf("Thoat chuong trinh...\n");
                break;

            default:
                printf("Lua chon khong hop le!\n");
        }

    } while (choice != 5);

    return 0;
}

