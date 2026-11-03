
#include <stdio.h>
#include <stdlib.h>

// Define the structure for a node
struct Node {
    int data;
    struct Node* next;
};

// Function to create a new node
struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("\n[Error] Memory allocation failed!\n");
        exit(1);
    }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

// 1. Insert at the beginning
void insertAtBeginning(struct Node** headRef, int data) {
    struct Node* newNode = createNode(data);
    newNode->next = *headRef;
    *headRef = newNode;
    printf("\nSuccessfully inserted %d at the beginning.\n", data);
}

// 2. Insert at the end
void insertAtEnd(struct Node** headRef, int data) {
    struct Node* newNode = createNode(data);

    if (*headRef == NULL) {
        *headRef = newNode;
        printf("\nSuccessfully inserted %d as the first element.\n", data);
        return;
    }

    struct Node* temp = *headRef;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
    printf("\nSuccessfully inserted %d at the end.\n", data);
}

// 3. Insert at a specific position (1-indexed)
void insertAtPosition(struct Node** headRef, int data, int position) {
    if (position < 1) {
        printf("\n[Error] Invalid position! Position must be 1 or greater.\n");
        return;
    }

    if (position == 1) {
        insertAtBeginning(headRef, data);
        return;
    }

    struct Node* temp = *headRef;
    // Traverse to the node right before the desired position
    for (int i = 1; i < position - 1 && temp != NULL; i++) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("\n[Error] Position %d is out of bounds! Current list is shorter.\n", position);
        return;
    }

    struct Node* newNode = createNode(data);
    newNode->next = temp->next;
    temp->next = newNode;
    printf("\nSuccessfully inserted %d at position %d.\n", data, position);
}

// Function to print the linked list
void displayList(struct Node* head) {
    if (head == NULL) {
        printf("\nThe list is currently empty.\n");
        return;
    }

    struct Node* temp = head;
    printf("\nCurrent Linked List: ");
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

// Function to safely free the memory of the entire list
void freeList(struct Node** headRef) {
    struct Node* current = *headRef;
    struct Node* nextNode;

    while (current != NULL) {
        nextNode = current->next;
        free(current);
        current = nextNode;
    }
    *headRef = NULL;
}

int main() {
    struct Node* head = NULL;
    int choice, data, position;

    while (1) {

        printf("\n    SINGLY LINKED LIST MENU      ");

        printf("\n1. Insert at Beginning");
        printf("\n2. Insert at End");
        printf("\n3. Insert at Specific Position");
        printf("\n4. Display List");
        printf("\n5. Exit");

        printf("\nEnter your choice (1-5): ");

        if (scanf("%d", &choice) != 1) {
            printf("\n[Error] Invalid input. Please enter a number.\n");
            while (getchar() != '\n'); // clear input buffer
            continue;
        }

        switch (choice) {
            case 1:
                printf("Enter the integer element to insert: ");
                scanf("%d", &data);
                insertAtBeginning(&head, data);
                break;

            case 2:
                printf("Enter the integer element to insert: ");
                scanf("%d", &data);
                insertAtEnd(&head, data);
                break;

            case 3:
                printf("Enter the integer element to insert: ");
                scanf("%d", &data);
                printf("Enter the position (1-indexed): ");
                scanf("%d", &position);
                insertAtPosition(&head, data, position);
                break;

            case 4:
                displayList(head);
                break;

            case 5:
                printf("\nFreeing memory allocations...\n");
                freeList(&head);
                printf("Exiting program. Goodbye!\n");
                exit(0);

            default:
                printf("\n[Error] Invalid choice! Please select an option between 1 and 5.\n");
        }
    }

    return 0;
}
