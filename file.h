//
// Created by tirea on 27/03/2025.
//
#ifndef FILE_H
#define FILE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

//Create the Struct with 2 self-referential structs
//创建具有 2 个自引用结构的结构
typedef struct node {
    char name[20]; //Each node contains a name
    char item[3][20]; //Holds users item //Make 2d array holds max 3 items
    int number_of_items; //Mainly used to tell for loop how many times to iterate as each user has different number of items
    struct node *link;  //creates a self-referential struct is a pointer, it points to the next user
    struct node *PreviousLink;
} node;

//Replaced struct node to Node so we do not need to keep typing struct node.
//替换为 Node，因此我们不需要一直键入 struct node。
typedef struct node Node;
typedef Node *NodePtr;

// 函数声明
void menu(void);
void Display_board(NodePtr *Head); // 修改为指针传递以更新 Head
void Print_board(NodePtr Head);
void Load_board(NodePtr *Head); // 修改为指针传递以更新 Head
void Edit_board(NodePtr Head);
void Save_board(NodePtr Head);
void remove_newline(char string[100]); // 更正函数名

#endif //FILE_H
