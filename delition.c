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

// ==================== INSERTION OPERATIONS ====================

void insertAtBeginning(struct Node** headRef, int data) {
    struct Node* newNode = createNode(data);
    newNode->next = *headRef;
    *headRef = newNode;
    printf("\nSuccessfully inserted %d at the beginning.\n", data);
}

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
    for (int i = 1; i < position - 1 && temp != NULL; i++) {
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("\n[Error] Position %d out of bounds!\n", position);
        return;
    }
    struct Node* newNode = createNode(data);
    newNode->next = temp->next;
    temp->next = newNode;
    printf("\nSuccessfully inserted %d at position %d.\n", data, position);
}

// ==================== DELETION OPERATIONS ====================

void deleteFromBeginning(struct Node** headRef) {
    if (*headRef == NULL) {
        printf("\n[Error] List is empty! Nothing to delete.\n");
        return;
    }
    struct Node* temp = *headRef;
    *headRef = (*headRef)->next;
    printf("\nSuccessfully deleted %d from the beginning.\n", temp->data);
    free(temp);
}

void deleteFromEnd(struct Node** headRef) {
    if (*headRef == NULL) {
        printf("\n[Error] List is empty! Nothing to delete.\n");
        return;
    }
    struct Node* temp = *headRef;
    if (temp->next == NULL) {
        *headRef = NULL;
        printf("\nSuccessfully deleted %d (the last remaining node).\n", temp->data);
        free(temp);
        return;
    }
    struct Node* prev = NULL;
    while (temp->next != NULL) {
        prev = temp;
        temp = temp->next;
    }
    prev->next = NULL;
    printf("\nSuccessfully deleted %d from the end.\n", temp->data);
    free(temp);
}

void deleteFromPosition(struct Node** headRef, int position) {
    if (*headRef == NULL) {
        printf("\n[Error] List is empty! Nothing to delete.\n");
        return;
    }
    if (position < 1) {
        printf("\n[Error] Invalid position! Position must be 1 or greater.\n");
        return;
    }
    if (position == 1) {
        deleteFromBeginning(headRef);
        return;
    }
    struct Node* temp = *headRef;
    struct Node* prev = NULL;
    for (int i = 1; i < position && temp != NULL; i++) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("\n[Error] Position %d out of bounds!\n", position);
        return;
    }
    prev->next = temp->next;
    printf("\nSuccessfully deleted %d from position %d.\n", temp->data, position);
    free(temp);
}

// NEW FUNCTION: Delete a specific element/value
void deleteElement(struct Node** headRef, int key) {
    if (*headRef == NULL) {
        printf("\n[Error] List is empty! Cannot search and delete.\n");
        return;
    }

    struct Node* temp = *headRef;

    // Case 1: If the element to be deleted is at the head node
    if (temp->data == key) {
        *headRef = temp->next;
        printf("\nSuccessfully deleted element %d from the list.\n", key);
        free(temp);
        return;
    }

    // Case 2: Search for the element while keeping track of the previous node
    while (temp->next != NULL && temp->next->data != key) {
        temp = temp->next;
    }

    // If element was not found in the list
    if (temp->next == NULL) {
        printf("\n[Result] Element %d not found in the list.\n", key);
        return;
    }

    // Node temp->next is the node to be deleted
    struct Node* targetNode = temp->next;
    temp->next = targetNode->next; // Bypass the node
    printf("\nSuccessfully deleted element %d from the list.\n", key);
    free(targetNode);
}

// ==================== UTILITY OPERATIONS ====================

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
        printf("\n    LINKED LIST MASTER MENU      ");

        printf("\n1. Insert at Beginning");
        printf("\n2. Insert at End");
        printf("\n3. Insert at Specific Position");
        printf("\n4. Delete from Beginning");
        printf("\n5. Delete from End");
        printf("\n6. Delete from Specific Position");
        printf("\n7. Delete Specific Element (By Value)");
        printf("\n8. Display List");
        printf("\n9. Exit");

        printf("\nEnter your choice (1-9): ");

        if (scanf("%d", &choice) != 1) {
            printf("\n[Error] Invalid input. Please enter a number.\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1:
                printf("Enter element to insert: ");
                scanf("%d", &data);
                insertAtBeginning(&head, data);
                break;
            case 2:
                printf("Enter element to insert: ");
                scanf("%d", &data);
                insertAtEnd(&head, data);
                break;
            case 3:
                printf("Enter element to insert: ");
                scanf("%d", &data);
                printf("Enter position: ");
                scanf("%d", &position);
                insertAtPosition(&head, data, position);
                break;
            case 4:
                deleteFromBeginning(&head);
                break;
            case 5:
                deleteFromEnd(&head);
                break;
            case 6:
                printf("Enter position to delete: ");
                scanf("%d", &position);
                deleteFromPosition(&head, position);
                break;
            case 7:
                printf("Enter the element value to delete: ");
                scanf("%d", &data);
                deleteElement(&head, data);
                break;
            case 8:
                displayList(head);
                break;
            case 9:
                printf("\nFreeing memory allocations...\n");
                freeList(&head);
                printf("Exiting program. Goodbye!\n");
                exit(0);
            default:
                printf("\n[Error] Invalid choice! Select between 1 and 9.\n");
        }
    }
    return 0;
}
