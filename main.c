#include <stdio.h>
#include <stdlib.h>
#include "file.h"

int main(void) {
    int choice = 0;
    char inputBuffer[100];

    // Create a sample list node for testing input
    UserNode myListNode = { "Sample List", "", NULL, NULL };
    UserNodePtr myList = &myListNode;  // Pointer to that node

    while (1) {
        menu();  // Show menu
        printf("Please enter your choice (1-7): ");
        if (fgets(inputBuffer, sizeof(inputBuffer), stdin) != NULL) {
            choice = atoi(inputBuffer);  // Convert input to int
        }

        switch (choice) {

            case 6:
                printf("Exiting program.\n");
            return 0;  // Exit the loop and program

            case 7:
                inputNewItem(myList);  // Add new item to the list
            break;

            default:
                printf("11111111.\n");  // For options 1-5
        }
    }

    return 0;
}
