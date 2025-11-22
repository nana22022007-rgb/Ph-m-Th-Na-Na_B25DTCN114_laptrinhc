
#include <stdio.h>
#include <string.h>

struct Date {
    int day;
    int month;
    int year;
};

struct Student {
    char id[20];
    char fullName[50];
    struct Date dob;
    char address[100];
    char phone[20];
};

void inputStudent(struct Student list[], int *n) {
    int i;
    printf("Nhap so luong sinh vien: ");
    scanf("%d", n);
    getchar();

    for (i = 0; i < *n; i++) {
        printf("\nSinh vien %d\n", i + 1);

        printf("Ma sinh vien: ");
        fgets(list[i].id, sizeof(list[i].id), stdin);
        list[i].id[strcspn(list[i].id, "\n")] = '\0';

        printf("Ho va ten: ");
        fgets(list[i].fullName, sizeof(list[i].fullName), stdin);
        list[i].fullName[strcspn(list[i].fullName, "\n")] = '\0';

        printf("Ngay sinh (ngay thang nam): ");
        scanf("%d %d %d", &list[i].dob.day, &list[i].dob.month, &list[i].dob.year);
        getchar();

        printf("Dia chi: ");
        fgets(list[i].address, sizeof(list[i].address), stdin);
        list[i].address[strcspn(list[i].address, "\n")] = '\0';

        printf("Dien thoai: ");
        fgets (list[i].phone, sizeof(list[i].phone), stdin);
        list[i].phone[strcspn(list[i].phone, "\n")] = '\0';
    }
}

void printStudents(struct Student list[], int n) {
    if (n == 0) {
        printf("Danh sach rong.\n");
        return;
    }

    int i;
    for (i = 0; i < n; i++) {
        printf("\nSinh vien %d\n", i + 1);
        printf("Ma SV: %s\n", list[i].id);
        printf("Ho ten: %s\n", list[i].fullName);
        printf("Ngay sinh: %02d/%02d/%04d\n", list[i].dob.day, list[i].dob.month, list[i].dob.year);
        printf("Dia chi: %s\n", list[i].address);
        printf("Dien thoai: %s\n", list[i].phone);
    }
}

void addStudent(struct Student list[], int *n) {
    int i = *n;
    getchar();

    printf("Ma sinh vien: ");
    fgets(list[i].id, sizeof(list[i].id), stdin);
    list[i].id[strcspn(list[i].id, "\n")] = '\0';

    printf("Ho va ten: ");
    fgets(list[i].fullName, sizeof(list[i].fullName), stdin);
    list[i].fullName[strcspn(list[i].fullName, "\n")] = '\0';

    printf("Ngay sinh (ngay thang nam): ");
    scanf("%d %d %d", &list[i].dob.day, &list[i].dob.month, &list[i].dob.year);
    getchar();

    printf("Dia chi: ");
    fgets(list[i].address, sizeof(list[i].address), stdin);
    list[i].address[strcspn(list[i].address, "\n")] = '\0';

    printf("Dien thoai: ");
    fgets(list[i].phone, sizeof(list[i].phone), stdin);
    list[i].phone[strcspn(list[i].phone, "\n")] = '\0';

    (*n)++;
}

void deleteStudent(struct Student list[], int *n, char id[]) {
    int i, pos = -1;

    for (i = 0; i < *n; i++) {
        if (strcmp(list[i].id, id) == 0) {
            pos = i;
            break;
        }
    }

    if (pos == -1) {
        printf("Khong tim thay ma sinh vien.\n");
        return;
    }

    for (i = pos; i < *n - 1; i++) {
        list[i] = list[i + 1];
    }

    (*n)--;
    printf("Da xoa thanh cong.\n");
}

void updateStudent(struct Student list[], int n, char id[]) {
    int i;

    for (i = 0; i < n; i++) {
        if (strcmp(list[i].id, id) == 0) {
            getchar();

            printf("Ho ten moi: ");
            fgets(list[i].fullName, sizeof(list[i].fullName), stdin);
            list[i].fullName[strcspn(list[i].fullName, "\n")] = '\0';

            printf("Ngay sinh moi (ngay thang nam): ");
            scanf("%d %d %d", &list[i].dob.day, &list[i].dob.month, &list[i].dob.year);
            getchar();

            printf("Dia chi moi: ");
            fgets(list[i].address, sizeof(list[i].address), stdin);
            list[i].address[strcspn(list[i].address, "\n")] = '\0';

            printf("Dien thoai moi: ");
            fgets(list[i].phone, sizeof(list[i].phone), stdin);
            list[i].phone[strcspn(list[i].phone, "\n")] = '\0';

            printf("Cap nhat thanh cong.\n");
            return;
        }
    }

    printf("Khong tim thay ma sinh vien.\n");
}

void sortByName(struct Student list[], int n) {
    int i, j;
    struct Student temp;

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (strcmp(list[i].fullName, list[j].fullName) > 0) {
                temp = list[i];
                list[i] = list[j];
                list[j] = temp;
            }
        }
    }

    printf("Da sap xep A-Z.\n");
}

void searchStudent(struct Student list[], int n, char id[]) {
    int i;

    for (i = 0; i < n; i++) {
        if (strcmp(list[i].id, id) == 0) {
            printf("Ma SV: %s\n", list[i].id);
            printf("Ho ten: %s\n", list[i].fullName);
            printf("Ngay sinh: %02d/%02d/%04d\n", list[i].dob.day, list[i].dob.month, list[i].dob.year);
            printf("Dia chi: %s\n", list[i].address);
            printf("Dien thoai: %s\n", list[i].phone);
            return;
        }
    }

    printf("Khong tim thay sinh vien.\n");
}

int main() {
    struct Student list[100];
    int n = 0;
    int choice;
    char id[20];

    do {
        printf("\n===== MENU =====\n");
        printf("1. Nhap danh sach sinh vien\n");
        printf("2. Hien thi danh sach sinh vien\n");
        printf("3. Them sinh vien\n");
        printf("4. Xoa sinh vien theo ma\n");
        printf("5. Cap nhat sinh vien theo ma\n");
        printf("6. Sap xep theo ho ten (A-Z)\n");
        printf("7. Tim kiem sinh vien theo ma\n");
        printf("8. Thoat\n");
        printf("Lua chon: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            inputStudent(list, &n);
            break;
        case 2:
            printStudents(list, n);
            break;
        case 3:
            addStudent(list, &n);
            break;
        case 4:
            printf("Nhap ma sinh vien can xoa: ");
            getchar();
            fgets(id, sizeof(id), stdin);
            id[strcspn(id, "\n")] = '\0';
            deleteStudent(list, &n, id);
            break;
        case 5:
            printf("Nhap ma sinh vien can cap nhat: ");
            getchar();
            fgets(id, sizeof(id), stdin);
            id[strcspn(id, "\n")] = '\0';
            updateStudent(list, n, id);
            break;
        case 6:
            sortByName(list, n);
            break;
        case 7:
            printf("Nhap ma sinh vien can tim: ");
            getchar();
            fgets(id, sizeof(id), stdin);
            id[strcspn(id, "\n")] = '\0';
            searchStudent(list, n, id);
            break;
        case 8:
            printf("Thoat chuong trinh.\n");
            break;
        default:
            printf("Lua chon khong hop le.\n");
        }
    } while (choice != 8);

    return 0;
}


