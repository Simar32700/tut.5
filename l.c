#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

struct Node* head = NULL;

struct Node* createNode(int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = value;
    newNode->next = NULL;
    return newNode;
}

void insertAtBeginning(int value) {
    struct Node* newNode = createNode(value);
    newNode->next = head;
    head = newNode;
    printf("%d inserted at beginning\n", value);
}

void insertAtEnd(int value) {
    struct Node* newNode = createNode(value);
    if (head == NULL) {
        head = newNode;
    } else {
        struct Node* temp = head;
        while (temp->next != NULL) temp = temp->next;
        temp->next = newNode;
    }
    printf("%d inserted at end\n", value);
}

void insertBefore(int key, int value) {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    if (head->data == key) {
        insertAtBeginning(value);
        return;
    }
    struct Node* temp = head;
    while (temp->next != NULL && temp->next->data != key) temp = temp->next;
    if (temp->next == NULL) {
        printf("Node %d not found\n", key);
    } else {
        struct Node* newNode = createNode(value);
        newNode->next = temp->next;
        temp->next = newNode;
        printf("%d inserted before %d\n", value, key);
    }
}

void insertAfter(int key, int value) {
    struct Node* temp = head;
    while (temp != NULL && temp->data != key) temp = temp->next;
    if (temp == NULL) {
        printf("Node %d not found\n", key);
    } else {
        struct Node* newNode = createNode(value);
        newNode->next = temp->next;
        temp->next = newNode;
        printf("%d inserted after %d\n", value, key);
    }
}

void deleteFromBeginning() {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    struct Node* temp = head;
    printf("%d deleted from beginning\n", head->data);
    head = head->next;
    free(temp);
}

void deleteFromEnd() {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    if (head->next == NULL) {
        printf("%d deleted from end\n", head->data);
        free(head);
        head = NULL;
        return;
    }
    struct Node* temp = head;
    while (temp->next->next != NULL) temp = temp->next;
    printf("%d deleted from end\n", temp->next->data);
    free(temp->next);
    temp->next = NULL;
}

void deleteNode(int key) {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    if (head->data == key) {
        struct Node* temp = head;
        head = head->next;
        printf("%d deleted\n", key);
        free(temp);
        return;
    }
    struct Node* temp = head;
    while (temp->next != NULL && temp->next->data != key) temp = temp->next;
    if (temp->next == NULL) {
        printf("Node %d not found\n", key);
    } else {
        struct Node* toDelete = temp->next;
        temp->next = temp->next->next;
        printf("%d deleted\n", key);
        free(toDelete);
    }
}

void search(int key) {
    struct Node* temp = head;
    int pos = 1;
    while (temp != NULL) {
        if (temp->data == key) {
            printf("Node %d found at position %d\n", key, pos);
            return;
        }
        temp = temp->next;
        pos++;
    }
    printf("Node %d not found\n", key);
}

void display() {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    struct Node* temp = head;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    int choice, value, key;
    while (1) {
        printf("\n1.Insert at Beginning\n2.Insert at End\n3.Insert Before\n4.Insert After\n5.Delete from Beginning\n6.Delete from End\n7.Delete Specific Node\n8.Search Node\n9.Display\n10.Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: 
                printf("Enter value: ");
                scanf("%d", &value);
                insertAtBeginning(value);
                break;
            case 2: 
                printf("Enter value: ");
                scanf("%d", &value);
                insertAtEnd(value);
                break;
            case 3: 
                printf("Enter key: ");
                scanf("%d", &key);
                printf("Enter value: ");
                scanf("%d", &value);
                insertBefore(key, value);
                break;
            case 4: 
                printf("Enter key: ");
                scanf("%d", &key);
                printf("Enter value: ");
                scanf("%d", &value);
                insertAfter(key, value);
                break;
            case 5: 
                deleteFromBeginning();
                break;
            case 6: 
                deleteFromEnd();
                break;
            case 7: 
                printf("Enter key to delete: ");
                scanf("%d", &key);
                deleteNode(key);
                break;
            case 8: 
                printf("Enter key to search: ");
                scanf("%d", &key);
                search(key);
                break;
            case 9: 
                display();
                break;
            case 10: 
                exit(0);
            default: 
                printf("Invalid choice\n");
        }
    }
}
