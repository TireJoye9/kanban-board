//
// Created by tirea on 27/03/2025.
//
#ifndef FILE_H
#define FILE_H

#include <stdio.h>

//Create the Struct with 2 self referencial structs
typedef struct usernode {

    char name[20]; //Holds users name
    char item[20]; //Holds users item
    struct usernode *next_userPtr;  //creates a self referential struct is a pointer, it points to the next user
    struct usernode *next_itemPtr;  //creates a self referential struct is a pointer, it points to the next item
} UserNode;

typedef UserNode *UserNodePtr;


void menu(void);//Prints out Menu
void getInput(const char *prompt, char *buffer, int size);//Get user input safely
void inputNewItem(UserNodePtr list);//Add item to list after input

#endif
