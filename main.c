#include <stdio.h>
#include "file.h"





//Kanban Board Program
int main(void) {
    //takes input from user
    //获取用户的输入
    int choice;
    NodePtr Head = NULL;


    //displays menu options
    //显示菜单选项
    menu();

   //Kanban Board Program
    while (1) {
        menu();
        printf("Enter your choice (1 - 6): ");
        scanf("%d", &choice);
        getchar(); // 清除换行符

        switch (choice) {
            case 1:
                Display_board(&Head);
            break;
            case 2:
                Load_board(&Head);
            break;
            case 3:
                Edit_board(Head);
            break;
            case 4:
                Edit_board(Head); // 保留组员的重复选项，可改为其他功能
            break;
            case 5:
                Save_board(Head);
            break;
            case 6:
                printf("Exiting program.\n");
            while (Head != NULL) {
                NodePtr temp = Head;
                Head = Head->link;
                free(temp);
            }
            return 0;
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}