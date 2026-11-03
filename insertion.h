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
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

// 1. Insert at the beginning of the list
void insertAtBeginning(struct Node** headRef, int data) {
    struct Node* newNode = createNode(data);
    newNode->next = *headRef;
    *headRef = newNode;
    printf("Inserted %d at the beginning.\n", data);
}

// 2. Insert at the end of the list
void insertAtEnd(struct Node** headRef, int data) {
    struct Node* newNode = createNode(data);

    // If the list is empty, make the new node the head
    if (*headRef == NULL) {
        *headRef = newNode;
        printf("Inserted %d as the first element (end).\n", data);
        return;
    }

    // Traverse to the last node
    struct Node* temp = *headRef;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
    printf("Inserted %d at the end.\n", data);
}

// 3. Insert at a specific position (1-indexed)
void insertAtPosition(struct Node** headRef, int data, int position) {
    if (position < 1) {
        printf("Invalid position! Position must be >= 1.\n");
        return;
    }

    // If inserting at position 1, use the beginning logic
    if (position == 1) {
        insertAtBeginning(headRef, data);
        return;
    }

    struct Node* newNode = createNode(data);
    struct Node* temp = *headRef;

    // Traverse to the node right before the desired position
    for (int i = 1; i < position - 1 && temp != NULL; i++) {
        temp = temp->next;
    }

    // If the position is out of bounds
    if (temp == NULL) {
        printf("Position %d out of bounds! Cannot insert %d.\n", position, data);
        free(newNode); // Clean up allocated memory
        return;
    }

    // Link the new node into the list
    newNode->next = temp->next;
    temp->next = newNode;
    printf("Inserted %d at position %d.\n", data, position);
}

// Function to print the linked list
void displayList(struct Node* head) {
    if (head == NULL) {
        printf("The list is empty.\n");
        return;
    }

    struct Node* temp = head;
    printf("Linked List: ");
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
    printf("Memory cleared successfully.\n");
}

int main() {

    struct Node* head = NULL;

    insertAtEnd(&head, 10);
    insertAtEnd(&head, 20);
    displayList(head);

    insertAtBeginning(&head, 5);
    displayList(head);

    insertAtPosition(&head, 15, 3);
    displayList(head);

    insertAtPosition(&head, 25, 6);


    freeList(&head);

    return 0;
}
