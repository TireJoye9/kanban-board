#include <stdio.h>
#include "file.h"





//Kanban Board Program
int main(void) {
    //takes input from user
    //获取用户的输入
    int choice;
    NodePtr Head;

    //displays menu options
    //显示菜单选项
    menu();

    //Can use switch statement, so user can select any number from 1 or 2.
    //可以使用 switch 语句，因此用户可以从 1 或 2 中选择任意数字。
    printf("Enter your choice (1 - 5): ");
    scanf("%d", &choice);

    /*

    while (1) {
        switch (choice) {
            case 1:
                Display_board(Head);
            break;
            case 2:
                Edit_board(Head);
            break;
            default:
                printf("Default case is Matched.");
            break;
        }

        */
    while (1) {
        Display_board(Head);
    }











        return 0;
    }

