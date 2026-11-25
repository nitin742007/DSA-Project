
#include <stdio.h>
#include <stdlib.h>

#define MAX_SEATS 100
#define MAX_WAITING 100


struct Passenger {
    int id;
    char name[50];
    int age;
    char source[50];
    char destination[50];
};


struct PassengerNode {
    struct Passenger p;
    struct PassengerNode *next;
};


struct Passenger queue[MAX_WAITING];

int front = 0;
int rear = -1;
int waitingCount = 0;

int nextID = 1;
int bookedCount = 0;


struct PassengerNode* createNode(struct Passenger p) {
    struct PassengerNode *newNode;

    newNode = (struct PassengerNode*)malloc(sizeof(struct PassengerNode));

    newNode->p = p;
    newNode->next = NULL;

    return newNode;
}

void addBookedPassenger(struct PassengerNode **head,
                        struct Passenger p) {
    struct PassengerNode *newNode = createNode(p);

    if (*head == NULL) {
        *head = newNode;
    } else {
        struct PassengerNode *temp = *head;

        while (temp->next != NULL) {
            temp = temp->next;
        }

        temp->next = newNode;
    }

    bookedCount++;
}

void enqueue(struct Passenger p) {
    if (waitingCount == MAX_WAITING) {
        printf("Waiting queue is full!\n");
        return;
    }

    rear = (rear + 1) % MAX_WAITING;

    queue[rear] = p;
    waitingCount++;

    printf("Passenger added to waiting queue.\n");
}


struct Passenger dequeue() {
    struct Passenger p = queue[front];

    front = (front + 1) % MAX_WAITING;
    waitingCount--;

    return p;
}


void addPassenger(struct PassengerNode **head) {
    struct Passenger p;

    p.id = nextID++;

    printf("Enter passenger name: ");
    scanf("%49s", p.name);

    printf("Enter age: ");
    scanf("%d", &p.age);

    printf("Enter source station: ");
    scanf("%49s", p.source);

    printf("Enter destination station: ");
    scanf("%49s", p.destination);

    if (bookedCount < MAX_SEATS) {
        addBookedPassenger(head, p);

        printf("Ticket booked successfully!\n");
        printf("Passenger ID: %d\n", p.id);
    } else {
        enqueue(p);

        printf("Passenger ID: %d\n", p.id);
    }
}


void displayPassengers(struct PassengerNode *head) {
    struct PassengerNode *temp = head;

    if (head == NULL) {
        printf("No booked passengers.\n");
        return;
    }

    printf("\n--- Booked Passengers ---\n");

    while (temp != NULL) {
        printf("\nID: %d", temp->p.id);
        printf("\nName: %s", temp->p.name);
        printf("\nAge: %d", temp->p.age);
        printf("\nSource: %s", temp->p.source);
        printf("\nDestination: %s\n",
               temp->p.destination);

        temp = temp->next;
    }
}

void searchPassenger(struct PassengerNode *head) {
    int id, found = 0;
    struct PassengerNode *temp = head;

    printf("Enter passenger ID: ");
    scanf("%d", &id);

    while (temp != NULL) {
        if (temp->p.id == id) {
            printf("Passenger found!\n");
            printf("Name: %s\n", temp->p.name);
            printf("Age: %d\n", temp->p.age);
            printf("Source: %s\n", temp->p.source);
            printf("Destination: %s\n",
                   temp->p.destination);

            found = 1;
            break;
        }

        temp = temp->next;
    }

    if (!found) {
        printf("Passenger not found in booked records.\n");
    }
}

void cancelPassenger(struct PassengerNode **head) {
    int id;
    struct PassengerNode *temp = *head;
    struct PassengerNode *previous = NULL;

    printf("Enter passenger ID to cancel: ");
    scanf("%d", &id);

    while (temp != NULL) {
        if (temp->p.id == id) {

            if (previous == NULL) {
                *head = temp->next;
            } else {
                previous->next = temp->next;
            }

            free(temp);
            bookedCount--;

            printf("Ticket cancelled successfully!\n");

            if (waitingCount > 0) {
                struct Passenger p = dequeue();

                addBookedPassenger(head, p);

                printf("Waiting passenger %s got a ticket.\n",
                       p.name);
            }

            return;
        }

        previous = temp;
        temp = temp->next;
    }

    printf("Passenger ID not found.\n");
}

void displayWaitingQueue() {
    int i, index;

    if (waitingCount == 0) {
        printf("Waiting queue is empty.\n");
        return;
    }

    printf("\n--- Waiting Queue ---\n");

    index = front;

    for (i = 0; i < waitingCount; i++) {
        printf("ID: %d  Name: %s\n",
               queue[index].id,
               queue[index].name);

        index = (index + 1) % MAX_WAITING;
    }
}

void sortPassengers(struct PassengerNode *head) {
    struct PassengerNode *temp;
    struct Passenger swap;
    int i;

    if (head == NULL) {
        printf("No passengers to sort.\n");
        return;
    }

    for (i = 0; i < bookedCount - 1; i++) {
        temp = head;

        while (temp->next != NULL) {
            if (temp->p.id > temp->next->p.id) {
                swap = temp->p;
                temp->p = temp->next->p;
                temp->next->p = swap;
            }

            temp = temp->next;
        }
    }

    printf("Passengers sorted by ID.\n");
    displayPassengers(head);
}

int main() {
    struct PassengerNode *head = NULL;
    int choice;

    do {
        printf("\n===== Railway Passenger Record Management =====\n");
        printf("1. Add Passenger\n");
        printf("2. Display Passengers\n");
        printf("3. Search Passenger\n");
        printf("4. Cancel Passenger Ticket\n");
        printf("5. Display Waiting Queue\n");
        printf("6. Sort Passengers by ID\n");
        printf("7. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addPassenger(&head);
                break;

            case 2:
                displayPassengers(head);
                break;

            case 3:
                searchPassenger(head);
                break;

            case 4:
                cancelPassenger(&head);
                break;

            case 5:
                displayWaitingQueue();
                break;

            case 6:
                sortPassengers(head);
                break;

            case 7:
                printf("Thank you for using the system!\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 7);

    return 0;
}
