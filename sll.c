#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

void insertFront(struct Node **head, int value) {
    struct Node *newnode = malloc(sizeof(struct Node));

    if (newnode == NULL)
        return;

    newnode->data = value;
    newnode->next = *head;
    *head = newnode;
}

void display(struct Node *head) {
    while (head != NULL) {
        printf("%d -> ", head->data);
        head = head->next;
    }
    printf("NULL\n");
}

int main(void) {
    struct Node *head = NULL;

    insertFront(&head, 20);
    insertFront(&head, 10);
    insertFront(&head, 5);

    display(head);

    while (head != NULL) {
        struct Node *temp = head;
        head = head->next;
        free(temp);
    }

    return 0;
}
