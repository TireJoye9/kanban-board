#include "file.h"
#include <string.h>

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
    NodePtr ptr = Head;
    while (ptr != NULL) {
        printf("%s\n", ptr->name);
        for (int i = 0; i < ptr->number_of_items; i++) {
            printf("    -%s\n", ptr->item[i]);
        }
        ptr = ptr->link;
    }
}

void Display_board(NodePtr *Head) {
    printf("==== Display Board ====\n");
    printf("\n");
    if (*Head == NULL) {
        printf("Board is empty\n");
        return;
    }
    Print_board(*Head);

    Print_board(*Head);

   // Create a default dashboard
    *Head = malloc(sizeof(Node));
    strcpy((*Head)->name, "Nick:");
    strcpy((*Head)->item[0], "3060 RTX");
    (*Head)->number_of_items = 1;
    (*Head)->link = NULL;
    (*Head)->PreviousLink = NULL;

    NodePtr current = malloc(sizeof(Node));
    strcpy(current->name, "Tim:");
    strcpy(current->item[0], "Quest 2");
    current->number_of_items = 1;
    current->link = NULL;
    (*Head)->link = current;
    current->PreviousLink = *Head;

    NodePtr current2 = malloc(sizeof(Node));
    strcpy(current2->name, "Dante:");
    strcpy(current2->item[0], "Oculus Quest 1");
    strcpy(current2->item[1], "3070 RTX");
    current2->number_of_items = 2;
    current2->link = NULL;
    current->link = current2;
    current2->PreviousLink = current;

    NodePtr current3 = malloc(sizeof(Node));
    strcpy(current3->name, "Abey:");
    strcpy(current3->item[0], "Oculus Pro");
    strcpy(current3->item[1], "Oculus Quest 1");
    current3->number_of_items = 2;
    current3->link = NULL;
    current2->link = current3;
    current3->PreviousLink = current2;

    Print_board(*Head);
}

void Load_board(NodePtr *Head) {
    char FileName[20];
    printf("==== Load Board ====\n");
    printf("Enter filename (ending in .dat): ");
    scanf("%s", FileName);
    FileName[strcspn(FileName, "\n")] = '\0'; // Remove newline characters
    getchar(); // Clear the newline character in the input buffer

    // 添加绝对路径
    char fullPath[100] = "C:\\Users\\huang\\Desktop\\assignment3xiujuntire-TireBranch\\";
    strcat(fullPath, FileName);
    printf("Trying to open file at: %s\n", fullPath);

    FILE *fp = fopen(fullPath, "r");
    if (fp == NULL) {
        printf("Error could not open file %s.\n", FileName);
        perror("Detailed error");
        return;
    }

    // Release the old linked list
    while (*Head != NULL) {
        NodePtr temp = *Head;
        *Head = (*Head)->link;
        free(temp);
    }
    *Head = NULL; // Make sure the Head is cleared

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
            if (*Head == NULL) {
                *Head = newNode;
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

void Edit_board(NodePtr Head) {
    bool name_found = false;
    int option;
    NodePtr ptr = Head;
    char name_to_edit[20];
    char item_to_edit[20];

    printf("==== Edit Board ====\n");
    printf("Enter the name of the list to edit: ");
    fgets(name_to_edit, 20, stdin);
    remove_newline(name_to_edit);

    while (ptr != NULL) {
        if (strcasecmp(ptr->name, name_to_edit) == 0) {
            name_found = true;
            break;
        }
        ptr = ptr->link;
    }

    if (!name_found) {
        printf("Could not find name '%s' in the list\n", name_to_edit);
        return;
    }

    while (1) {
        printf("Options:\n");
        printf("1. Edit an item\n");
        printf("2. Add a new item\n");
        printf("3. Delete an item\n");
        printf("4. Return to main menu\n");
        printf("Enter your option: ");
        scanf("%d", &option);
        getchar(); 

        switch (option) {
            case 1:
                printf("Enter the name of the item to edit: ");
                fgets(item_to_edit, 20, stdin);
                remove_newline(item_to_edit);
                for (int i = 0; i < ptr->number_of_items; i++) {
                    if (strcasecmp(ptr->item[i], item_to_edit) == 0) {
                        printf("Enter new name for item '%s': ", item_to_edit);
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
                if (ptr->number_of_items < 3) {
                    printf("Enter the name of the new item: ");
                    fgets(item_to_edit, 20, stdin);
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
                fgets(item_to_edit, 20, stdin);
                remove_newline(item_to_edit);
                for (int i = 0; i < ptr->number_of_items; i++) {
                    if (strcasecmp(ptr->item[i], item_to_edit) == 0) {
                        for (int j = i; j < ptr->number_of_items - 1; j++) {
                            strcpy(ptr->item[j], ptr->item[j + 1]);
                        }
                        ptr->number_of_items--;
                        name_found = true;
                        break;
                    }
                }
                if (!name_found) printf("Item not found\n");
                break;
            case 4:
                return;
            default:
                printf("Enter valid option\n");
        }
        name_found = false; 
    }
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

// Function to remove new line from fgets
void remove_newline(char string[100]) {
    void remove_newline(char string[100]) {
        size_t len = strlen(string);
        if (len > 0 && string[len - 1] == '\n') {
            string[len - 1] = '\0';
            len--;
        }
        if (len > 0 && string[len - 1] == '\r') {
            string[len - 1] = '\0';
        }
    }
}
