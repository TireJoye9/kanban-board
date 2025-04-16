//
// Created by tirea and Xijun on 27/03/2025.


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

     char name[100]; //Each node contains a name
     char item[3][100]; //Holds users item //Make 2d array holds max 3 items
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
    printf("\n");
}

void Print_Display_board(NodePtr Head)
 {
    //Prints out display board to terminal
    Print_board(Head);
 }



void Edit_board(NodePtr *Head) {
    //Deleting nodes and adding them and so on.

    int option;
    char name_to_edit[100];
    char new_name[100];
    char delete_name[100];

    while (1) {
        NodePtr ptr = NULL;
        bool name_found = false;

        printf("==== Options ====\n");
        printf("1. Edit the name of a list\n");
        printf("2. Add a new list\n");
        printf("3. Delete a list\n");
        printf("4. Return to main menu\n");
        printf("Enter your option: ");
        scanf("%d", &option);
        getchar(); // Clear leftover newline from input buffer

        switch (option) {
            case 1:
                printf("Enter the name of the list to edit:\n");
                fgets(name_to_edit, 100, stdin);
                remove_newline(name_to_edit);

                ptr = *Head;
                while (ptr != NULL) {
                    if ((strcasecmp(ptr->name, name_to_edit) == 0)) {
                        name_found = true;
                        break;
                    }
                    ptr = ptr->link;
                }

                if (name_found) {
                    printf("Enter a new name for list '%s':  ", ptr->name);
                    fgets(new_name, 100, stdin);
                    remove_newline(new_name);
                    //Ensure it's null-terminated
                    //19 is max characters that can be included, so last character will always have a null
                    new_name[19] = '\0';
                    strcpy(ptr->name, new_name);
                } else {
                    printf("Can't find list.\n");
                    return;
                }
                break;

            case 2:
                printf("Enter the name of the list to add:\n");
                fgets(new_name, 100, stdin);
                remove_newline(new_name);

                NodePtr NewNode = malloc(sizeof(Node));
                if (NewNode == NULL) {
                    printf("Memory allocation error.\n");
                    return;
                }
                strcpy(NewNode->name, new_name);
                NewNode->link = NULL;

                if (*Head == NULL) {
                    // Empty list case
                    NewNode->PreviousLink = NULL;
                    *Head = NewNode;
                } else {
                    // Find last node
                    ptr = *Head;
                    while (ptr->link != NULL) {
                        ptr = ptr->link;
                    }
                    ptr->link = NewNode;
                    NewNode->PreviousLink = ptr;
                }
                break;

            case 3:
                printf("Enter the name of the list to delete: ");
                fgets(delete_name, 100, stdin);
                remove_newline(delete_name);

                ptr = *Head;
                name_found = false;
                while (ptr != NULL) {
                    if ((strcasecmp(ptr->name, delete_name) == 0)) {
                        name_found = true;
                        break;
                    }
                    ptr = ptr->link;
                }

                if (name_found) {
                    NodePtr temp = ptr;

                    // If the node to delete is the head, update the head pointer
                    if (ptr->PreviousLink == NULL) {
                        *Head = ptr->link;  // Move head to next node
                        if (*Head != NULL) {
                            (*Head)->PreviousLink = NULL;  // Remove backward link
                        }
                    } else {
                        // Link previous node to next node
                        ptr->PreviousLink->link = ptr->link;

                        // If there's a next node, link it back to previous node
                        if (ptr->link != NULL) {
                            ptr->link->PreviousLink = ptr->PreviousLink;
                        }
                    }

                    // Free the memory
                    free(ptr);
                    printf("Name Deleted\n");
                } else {
                    printf("Can't find list.\n");
                }
                break;

            case 4:
                return;

            default:
                printf("Invalid option.\n");
            fflush(stdin);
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



    void Save_board(NodePtr *Head) {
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

    NodePtr ptr = *Head;
    while (ptr != NULL) {
        fprintf(fp, "%s\n", ptr->name);
        for (int i = 0; i < ptr->number_of_items; i++) {
            fprintf(fp, "%s\n", ptr->item[i]);
        }
        ptr = ptr->link;
    }
    fclose(fp);
}



void Edit_List(NodePtr *Head) {
    bool list_found = false;
    int option;
    NodePtr ptr = *Head;
    char name_to_edit[20];
    char item_to_edit[20];
    char new_item_name[20];

    printf("==== Edit Board ====\n");
    printf("Enter the name of the list to edit: ");
    fgets(name_to_edit, sizeof(name_to_edit), stdin);
    remove_newline(name_to_edit);

    while (ptr != NULL) {
        if (strcasecmp(ptr->name, name_to_edit) == 0) {
            list_found = true;
            break;
        }
        ptr = ptr->link;
    }

    if (!list_found) {
        printf("Could not find name '%s' in the list\n", name_to_edit);
        return;
    }

    while (1) {
        printf("\nOptions:\n");
        printf("1. Edit an item\n");
        printf("2. Add a new item\n");
        printf("3. Delete an item\n");
        printf("4. Return to main menu\n");
        printf("Enter your option: ");
        if (scanf("%d", &option) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n'); // clear input buffer
            continue;
        }
        getchar(); // clear newline left by scanf

        switch (option) {
            case 1:
                printf("Enter the name of the item to edit: ");
                fgets(item_to_edit, sizeof(item_to_edit), stdin);
                remove_newline(item_to_edit);

                list_found = false;
                for (int i = 0; i < ptr->number_of_items; i++) {
                    if (strcasecmp(ptr->item[i], item_to_edit) == 0) {
                        printf("Enter new name for item '%s': ", ptr->item[i]);
                        fgets(new_item_name, sizeof(new_item_name), stdin);
                        remove_newline(new_item_name);
                        strncpy(ptr->item[i], new_item_name, sizeof(ptr->item[i]) - 1);
                        ptr->item[i][sizeof(ptr->item[i]) - 1] = '\0';
                        list_found = true;
                        break;
                    }
                }
                if (!list_found) printf("Item not found\n");
                break;

            case 2:
                if (ptr->number_of_items < 3) {
                    printf("Enter the name of the new item: ");
                    fgets(item_to_edit, sizeof(item_to_edit), stdin);
                    remove_newline(item_to_edit);
                    strncpy(ptr->item[ptr->number_of_items], item_to_edit, sizeof(ptr->item[0]) - 1);
                    ptr->item[ptr->number_of_items][sizeof(ptr->item[0]) - 1] = '\0';
                    ptr->number_of_items++;
                } else {
                    printf("Cannot add more items, max limit reached\n");
                }
                break;

            case 3:
                printf("Enter the name of the item to delete: ");
                fgets(item_to_edit, sizeof(item_to_edit), stdin);
                remove_newline(item_to_edit);

                list_found = false;
                for (int i = 0; i < ptr->number_of_items; i++) {
                    if (strcasecmp(ptr->item[i], item_to_edit) == 0) {
                        for (int j = i; j < ptr->number_of_items - 1; j++) {
                            strcpy(ptr->item[j], ptr->item[j + 1]);
                        }
                        ptr->number_of_items--;
                        list_found = true;
                        break;
                    }
                }
                if (!list_found) printf("Item not found\n");
                break;

            case 4:
                return;

            default:
                printf("Enter valid option\n");
                break;
        }
    }
}













#endif //FILE_H

