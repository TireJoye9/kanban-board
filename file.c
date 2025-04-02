#include "file.h"
#include <stdlib.h>
#include <string.h>

// Prints out Menu
void menu(void)
{
    printf("Menu:\n");
    printf("1. Display Board\n");
    printf("2. Load Board from a file\n");
    printf("3. Edit Board\n");
    printf("4. Edit Board\n");
    printf("5. Save board to a file\n");
    printf("6. Quit\n");
    printf("7. Input test (add one item)\n");
}

// Safely gets user input and removes newline
void getInput(const char *prompt, char *buffer, int size) {

    printf("%s", prompt);
    if (fgets(buffer, size, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';  // Remove newline character

        }
    }
}

// Add new item to list
void inputNewItem(UserNodePtr list) {
    char newItem[100];

    getInput("Please enter a new item: ", newItem, sizeof(newItem));// ask the user to input an item name


    UserNodePtr newNode = (UserNodePtr)malloc(sizeof(UserNode));//create a new memory fot the item
    if (newNode == NULL) {
        printf("Error\n");
        return;
    }
    // Copy the input into the item
    strncpy(newNode->item, newItem, sizeof(newNode->item) - 1);

    newNode->item[sizeof(newNode->item) - 1] = '\0';

    newNode->next_itemPtr = NULL;

    // PUT THE new item at the beginningl
    newNode->next_itemPtr = list->next_itemPtr;
    list->next_itemPtr = newNode;

    printf("Added item: %s\n", newNode->item);
}
