//
// Created by tirea on 27/03/2025.
//
#include <stdio.h>

#ifndef FILE_H
#define FILE_H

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

//Create the Struct with 2 self referencial structs
 typedef struct {

    char name[20]; //Holds users name
    char item[20]; //Holds users item
    struct usernode *next_userPtr;  //creates a self referential struct is a pointer, it points to the next user
    struct usernode *next_itemPtr;  //creates a self referential struct is a pointer, it points to the next item
}usernode;

typedef struct usernode UserNode; //Replaced struct usernode to
typedef UserNode *UserNodePtr;



#endif //FILE_H
