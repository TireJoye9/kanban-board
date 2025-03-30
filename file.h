//
// Created by tirea on 27/03/2025.
//
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef FILE_H
#define FILE_H


//Create the Struct with  self-referential struct
//创建具有 2 个自引用结构的结构
 typedef struct node {

     char name[20]; //Each node contains a name
     char item[3][20]; //Holds users item //Make 2d array holds max 3 items
     int number_of_items; //Mainly used to tell for loop how many times to iterate as each user has different number of items
     struct node *link;  //creates a self-referential struct is a pointer, it points to the next user, links together nodes
 }node;


//替换为 UserNode，因此我们不需要一直键入 struct node。
//Replaced struct node to UserNode so we do not need to keep typing struct node.
typedef struct node Node;
typedef Node *NodePtr;


//Prints out Menu
void menu(void)
{
  printf("Menu:\n");
  printf("1. Display Board\n");
  printf("2. Load Board from a file\n");
  printf("3. Edit Board\n");
  printf("4. Edit Board\n");
  printf("5. Save board to a file\n");
  printf("6. Quit\n");
}
//Function To print out linked list
void Print_board(NodePtr Head) {

    //Want to display this linked list
    NodePtr ptr = NULL;
    ptr = Head;
    while (ptr != NULL ) {
        printf("%s\n", ptr->name);
        //Iterates over number of Items each node has.
        for (int i = 0; i < ptr->number_of_items; i++) {
            printf("    -%s\n", ptr->item[i]);
        }
        ptr = ptr->link;
    }
}

void Display_board(NodePtr Head)
 {

    //
    printf("==== Display Board ====\n");
    printf("\n");
    //Creating linked list for Display board.
    //create memory for first node
    Head = NULL;
    Head = malloc(sizeof(Node));
    //Add data into linked list
    strcpy(Head->name, "Nick:");
    strcpy(Head->item[0], "3060 RTX");
    Head->number_of_items = 1;
    Head->link = NULL;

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

    Print_board(Head);

    free(Head);
    free(current);
    free(current2);
    free(current3);
 }








#endif //FILE_H
