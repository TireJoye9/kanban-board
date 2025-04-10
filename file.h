//
// Created by tirea on 27/03/2025.


#ifndef FILE_H
#define FILE_H

//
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
 }node;


//替换为 UserNode，因此我们不需要一直键入 struct node。
//Replaced struct node to UserNode so we do not need to keep typing struct node.
typedef struct node Node;
typedef Node *NodePtr;


//Prints out Menu
void menu(void)
{
  printf("==== Menu ====\n");
  printf("1. Display Board\n");
  printf("2. Load Board from a file\n");
  printf("3. Edit List\n");
  printf("4. Edit Board\n");
  printf("5. Save board to a file\n");
  printf("6. Quit\n");
}


//  Function to remove new line from fgets
void remove_newline(char string[100]) {
    size_t len = strlen(string);
    if (len > 0 && string[len - 1] == '\n' || string[len - 1] == '\r') {
        string[len - 1] = '\0';
        len--;
    }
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

void Print_Display_board(NodePtr Head)
 {
    //Prints out display board to terminal
    Print_board(Head);
 }



void Edit_board(NodePtr Head) {
    //Deleting nodes and adding them and so on.

    int option;
    char name_to_edit[100];
    char new_name[100];
    char delete_name[100];


    while (1)
    {
        NodePtr ptr = NULL;
        ptr = Head;
        bool name_found = false;
        printf("==== Options ====\n");
        printf("1. Edit the name of a list\n");
        printf("2. Add a new list\n");
        printf("3. Delete a list\n");
        printf("4. Return to main menu\n");
        printf("Enter your option: ");
        scanf("%d", &option);

        switch (option) {
            case 1:
                printf("Enter the name of the list to edit:\n");
            fflush(stdin);
            fgets(name_to_edit, 100, stdin);
            remove_newline(name_to_edit);
            while ( ptr != NULL ) {

                if ((strcasecmp(ptr->name, name_to_edit) == 0)) {
                    name_found = true;
                    break;
                }
                ptr = ptr->link;
            }
            if (name_found) {
                printf("Enter a new name for list '%s':  ", ptr->name);
                fgets(name_to_edit, 100, stdin);
                remove_newline(name_to_edit);
                //Ensure its null terminated
                //19 is max characters that can be included, so last charaacter will always have a null
                ptr->name[19] = '\0';
                strcpy(ptr->name, name_to_edit);
            }
            else {
                printf("Can't find list.\n");
                return;
            }
            break;

            case 2:
                printf("Enter the name of the list to add:\n");
            fflush(stdin);
            fgets(new_name, 100, stdin);
            remove_newline(new_name);
            ptr = Head;
            NodePtr NewNode = malloc(sizeof(Node));

            
            memset(NewNode, 0, sizeof(Node));

            while (ptr->link != NULL) {
                ptr = ptr->link;
            }
            ptr->link = NewNode;
            NewNode->PreviousLink = ptr;
            NewNode->link = NULL;
            strcpy(NewNode->name, new_name);


            printf("List '%s' added.\n", NewNode->name);
            break;

            case 3:
                printf("Enter the name of the list to delete: ");
            fflush(stdin);
            fgets(delete_name, 100, stdin);
            remove_newline(delete_name);

            while (ptr != NULL) {
                if ((strcasecmp(ptr->name, delete_name) == 0)) {
                    name_found = true;
                    break;
                }
                ptr = ptr->link;
            }
            if (ptr == Head) {

                Head = ptr->link;
                if (Head != NULL) {
                    Head->PreviousLink = NULL;
                }
                free(ptr);
                printf("Name deleted.\n");
            } else {

                ptr->PreviousLink->link = ptr->link;
                if (ptr->link != NULL) {
                    ptr->link->PreviousLink = ptr->PreviousLink;
                }
                free(ptr);
                printf("Name deleted.\n");
            }

                break;
            case 4:
                return;
            default:
                printf("Invalid option.\n");
            break;
        }

    }
}



void Load_board(NodePtr Head) {
    char FileName[20];
    printf("==== Load Board ====\n");
    printf("Enter filename (ending in .dat): ");
    scanf("%s", FileName);
    FileName[strcspn(FileName, "\n")] = '\0'; // Remove newline characters
    getchar(); // Clear the newline character in the input buffer

    FILE *fp = fopen(FileName, "r");
    if (fp == NULL) {
        printf("Error could not open file %s.\n", FileName);
        perror("Detailed error\n");
        return;
    }

    // Release the old linked list
    while (Head != NULL) {
        NodePtr temp = Head;
        Head = (Head)->link;
        free(temp);
    }
    Head = NULL; // Make sure the Head is cleared

    NodePtr current = NULL;
    char line[100];
    while (fgets(line, sizeof(line), fp) != NULL) {
        remove_newline(line);
        printf("Processing line: '%s'\n", line);
        if (strchr(line, ':') != NULL) {
            printf("Found list name: %s\n", line); //Debug information
            NodePtr newNode = malloc(sizeof(Node));
            if (newNode == NULL) {
                printf("Memory allocation failed\n");
                fclose(fp);
                return;
            }
            strncpy(newNode->name, line, sizeof(newNode->name) - 1);
            newNode->name[sizeof(newNode->name) - 1] = '\0';
            newNode->number_of_items = 0;
            newNode->link = NULL;
            newNode->PreviousLink = current;
            if (Head == NULL) {
                Head = newNode;
            } else {
                current->link = newNode;
            }
            current = newNode;
        } else if (current != NULL && current->number_of_items < 3) {
            printf("Adding item to %s: %s\n", current->name, line); ///Debug information
            strncpy(current->item[current->number_of_items], line, sizeof(current->item[0]) - 1);
            current->item[current->number_of_items][sizeof(current->item[0]) - 1] = '\0';
            current->number_of_items++;
        }
    }
    fclose(fp);
}



    void Save_board(NodePtr Head) {
    char FileName[20];
    printf("==== Save Board ====\n");
    printf("Enter filename (ending in .dat): ");
    scanf("%s", FileName);
    getchar();

    FILE *fp = fopen(FileName, "w");
    if (fp == NULL) {
        printf("Error could not open file %s.\n", FileName);
        return;
    }

    NodePtr ptr = Head;
    while (ptr != NULL) {
        fprintf(fp, "%s\n", ptr->name);
        for (int i = 0; i < ptr->number_of_items; i++) {
            fprintf(fp, "%s\n", ptr->item[i]);
        }
        ptr = ptr->link;
    }
    fclose(fp);
}



void Edit_List(NodePtr Head) {

    //Linked list can only be displayed within display
    bool name_found = false;
    int option;
    NodePtr ptr = Head;
    char name_to_edit[20];
    char item_to_edit[20];
    char new_name[100];
    char delete_name[100];

    printf("==== Edit Board ====\n");
    label:
    printf("Enter the name of the list to edit: ");
    fgets(name_to_edit, 20, stdin);
    remove_newline(name_to_edit);

    while (ptr != NULL) {
        if (strcasecmp(ptr->name, name_to_edit) == 0) {
            name_found = true;
            break;
        }
        printf("Ptr-> name = %s, Name to edit = %s\n", ptr->name, name_to_edit); //for debugging
        ptr = ptr->link;
    }

    if (!name_found) {
        printf("Could not find name '%s' in the list\n", name_to_edit);
        return;
    }
    while (1) {
        name_found = false;
        printf("Options:\n");
        printf("1. Edit an item\n");
        printf("2. Add a new item\n");
        printf("3. Delete an item\n");
        printf("4. Return to main menu\n");
        printf("Enter your option:\n");
        scanf("%d", &option);
        getchar(); 

        switch (option) {
            case 1:
                printf("Enter the name of the item to edit: ");
                fgets(item_to_edit, 20, stdin);
                remove_newline(item_to_edit);
                for (int i = 0; i < ptr->number_of_items; i++) {
                    if (strcasecmp(ptr->item[i], item_to_edit) == 0) {
                        printf("Enter new name for item '%s': ", ptr->item[i]);
                        fgets(item_to_edit, 20, stdin);
                        remove_newline(item_to_edit);
                        strncpy(ptr->item[i], item_to_edit, sizeof(ptr->item[i]) - 1);
                        ptr->item[i][sizeof(ptr->item[i]) - 1] = '\0';
                        name_found = true;
                        break;
                    }
                }
                if (!name_found) printf("Item not found\n");
                break;
            case 2:
                printf("Enter the name of the list to add:\n");
            fflush(stdin);
            fgets(new_name, 100, stdin);
            remove_newline(new_name);
            ptr = Head;
            NodePtr NewNode = NULL;
            NewNode = malloc(sizeof(Node));

            //find last node
            while (ptr->link != NULL) {
                ptr = ptr->link;
            }
            // *** 关键：对新分配的节点进行清零，防止打印垃圾字符
            memset(NewNode, 0, sizeof(Node));

            ptr->link = NewNode;
            NewNode->PreviousLink = ptr;
            NewNode->link = NULL;
            strcpy(NewNode->name, new_name);

            //可以加一句提示，告诉用户已经成功添加
            printf("List '%s' added.\n", NewNode->name);

            break;
            case 3:
                printf("Enter the name of the item to delete: ");
                fgets(item_to_edit, 20, stdin);
                remove_newline(item_to_edit);
                for (int i = 0; i < ptr->number_of_items; i++) {
                    if (strcasecmp(ptr->item[i], item_to_edit) == 0) {
                        for (int j = i; j < ptr->number_of_items - 1; j++) {
                            strcpy(ptr->item[j], ptr->item[j + 1]);
                        }
                        ptr->number_of_items--;
                        name_found = true;
                    }
                }
                if (!name_found) printf("Item not found\n");
                break;
            case 4:
                return;
            default:
                printf("Enter valid option\n");
            break;
        }
        name_found = false; 
    }
}










#endif //FILE_H

