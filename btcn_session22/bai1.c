#include<stdio.h>
#include<string.h>
#define MAX 100
struct Student{
	char name[50];
	int age;
	float grade;
	
};
int main(){
	int choice,i;
	struct Student students[MAX];
	int count = 0;
	float sum = 0;
	do {
	printf("\n---------------MENU----------------\n");
	printf("1.Nhap thong tin hoc sinh\n");
	printf("2.Hien thi thong tin hoc sinh\n");
	printf("3.Tinh diem trung binh cua tat ca hoc sinh\n");
	printf("4.Thoat\n");
	printf("Lua chon cua ban: \n");
	scanf("%d",&choice);
	getchar();
	switch(choice){
		case 1:
			if(count<MAX){
				printf("Nhap ten: ");
				fgets(students[count].name,sizeof(students[count].name),stdin);
				getchar();
				students[count].name[strcspn(students[count].name,"\n")]='\0';
				printf("Nhap tuoi: ");
				scanf("%d",&students[count].age);
				printf("Nhap diem: ");
				scanf("%f",&students[count].grade);
				getchar();
				count++;
			}else{
				printf("Da day dung luong!");
			}
			printf("Da them thanh cong hoc sinh!");
			break;
		case 2:
			if(count==0){
				printf("Chua co danh sach hoc sinh!");
			}else{
				for(i=0;i<count;i++){
				printf("%d Name: %s | Age: %d | Grade: %.1f \n",i+1,students[i].name,students[i].age,students[i].grade);
			}
			}
			break;
		case 3:
			if(count==0){
				printf("Chua co danh sach hoc sinh!");
				
			}else{
				for(i=0;i<count;i++){
				sum+=students[i].grade;
			}
			printf("Diem trung binh cua cac hoc sinh la %.1f",sum/count);
			}
			break;
		case 4:
			printf("Chuong trinh ket thuc! ");
			break;
		default:
			printf("Vui long nhap tu 1-4");
	}
	}while(choice!=4);
	
}
