#include <stdio.h>
#include "file.h"





//Kanban Board Program
int main(void) {
    //Had to put linked list in main function so it other functions could have access to it
    //takes input from user
    //获取用户的输入
    int choice;
    NodePtr Head = NULL;
    NodePtr *HeadPtr = NULL;

    //Linked list is global
    //create memory for first node
    Head = NULL;
    Head = malloc(sizeof(Node));
    //Add data into linked list
    strcpy(Head->name, "Nick");
    strcpy(Head->item[0], "3060 RTX");
    Head->number_of_items = 1;
    Head->link = NULL;
    Head->PreviousLink = NULL;

    NodePtr current = NULL;
    //2nd node
    current = malloc(sizeof(Node));
    //Adds in data
    strcpy(current->name, "Tim");
    strcpy(current->item[0], "Quest 2");
    current->number_of_items = 1;
    //2nd node next node is null
    current->link = NULL;
    //Our head link, now points to this link, connecting them
    Head->link = current;
    //Links back to Previous Link
    current->PreviousLink = Head;

    NodePtr current2 = NULL;
    // 3rd node
    current2 = malloc(sizeof(Node));
    //adds in data
    strcpy(current2->name, "Dante");
    strcpy(current2->item[0], "Oculus Quest 1");
    strcpy(current2->item[1], "3070 RTX");
    current2->number_of_items = 2;
    //link after current2 doesn't exist , so its null
    current2->link = NULL;
    //we link our previous node to this current node
    current->link = current2;
    //Links current2 back to current
    current2->PreviousLink = current;

    NodePtr current3 = NULL;
    //4th node
    current3 = malloc(sizeof(Node));
    strcpy(current3->name, "Abey");
    strcpy(current3->item[0], "Oculus Pro");
    strcpy(current3->item[1], "Oculus Quest 1");
    current3->number_of_items = 2;
    //Linked to nothing
    current3->link = NULL;
    //Links current2 to current 3
    current2->link = current3;
    //Links current3 back to current2
    current3->PreviousLink = current2;


   //Kanban Board Program
    //Ascii Art
    printf("=====================================\n");
    printf("         KANBAN BOARD SYSTEM         \n");
    printf("=====================================\n\n");
    while (1) {
        menu();
        printf("Enter your choice (1 - 6): ");
        scanf("%d", &choice);
        getchar(); // 清除换行符

        switch (choice) {
            case 1:
                Print_board(Head);
            break;
            case 2:
                Load_board(Head);
            break;
            case 3:
                Edit_List(&Head);
            break;
            case 4:
                Edit_board(&Head ); // 保留组员的重复选项，可改为其他功能
            break;
            case 5:
                Save_board(&Head);
            break;
            case 6:
                printf("Exiting program.\n");
            while (Head != NULL) {
                NodePtr temp = Head;
                Head = Head->link;
                free(temp);
                //Freeing all memory allocated
                free(Head);
                free(current);
                free(current2);
                free(current3);
            }
            return 0;
            default:
                printf("Invalid choice\n");
        }
    }


}