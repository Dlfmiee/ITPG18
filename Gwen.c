#include<stdio.h>

int main()
{
    char name[50];
    char studentID[20];
    char serviceCode[10];

    int quantity;
    int copies;

    printf("=====UNIMAS PRINT CENTRE=====\n");

    printf("Enter customer name: ");
    scanf("%c",&name);

    printf("Enter Student/Staff ID: ");
    scanf("%c",&studentID);

    printf("Enter Service Code: ");
    scanf("%c",&serviceCode);

    printf("Enter Quantity: ");
    scanf("%d",&quantity);

    printf("Enter number of copies: ");
    scanf("%d",&copies);

    printf("\n=====CUSTOMER INFORMATION=====\n");

    printf("Customer Name:%c\n",name);
    printf("Student/Staff ID: %c\n",studentID);
    printf("Service Code: %c\n",serviceCode);
    printf("Quantity: %d\n",quantity);
    printf("Copies: %d\n",copies);

    return 0;
}