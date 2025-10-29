#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 50

// Structure for an order
typedef struct {
    int orderID;
    char customerName[50];
    char foodItem[50];
} Order;

// Queue structure
typedef struct {
    Order orders[MAX];
    int front;
    int rear;
} Queue;

// Initialize queue
void initializeQueue(Queue *q) {
    q->front = -1;
    q->rear = -1;
}

// Check if queue is empty
int isEmpty(Queue *q) {
    return q->front == -1;
}

// Check if queue is full
int isFull(Queue *q) {
    return (q->rear + 1) % MAX == q->front;
}

// Add order to queue
void enqueue(Queue *q, Order o) {
    if (isFull(q)) {
        printf("Queue is full! Cannot add more orders.\n");
        return;
    }
    if (isEmpty(q)) {
        q->front = 0;
    }
    q->rear = (q->rear + 1) % MAX;
    q->orders[q->rear] = o;
    printf("Order %d added to the queue.\n", o.orderID);
}

// Process order from queue
void dequeue(Queue *q) {
    if (isEmpty(q)) {
        printf("No orders to process.\n");
        return;
    }
    Order o = q->orders[q->front];
    printf("Processing Order %d: %s - %s\n", o.orderID, o.customerName, o.foodItem);

    if (q->front == q->rear) {
        // Queue becomes empty
        q->front = q->rear = -1;
    } else {
        q->front = (q->front + 1) % MAX;
    }
}

// Display all orders in queue
void displayQueue(Queue *q) {
    if (isEmpty(q)) {
        printf("No orders in queue.\n");
        return;
    }
    printf("Orders in Queue:\n");
    int i = q->front;
    while (1) {
        printf("Order %d: %s - %s\n", q->orders[i].orderID, q->orders[i].customerName, q->orders[i].foodItem);
        if (i == q->rear) break;
        i = (i + 1) % MAX;
    }
}

int main() {
    Queue q;
    initializeQueue(&q);

    int choice;
    Order o;

    do {
        printf("\n1. Add Order\n2. Process Order\n3. Display Orders\n4. Exit\nEnter your choice: ");
        scanf("%d", &choice);
        getchar(); // consume newline

        switch(choice) {
            case 1:
                printf("Enter Order ID: ");
                scanf("%d", &o.orderID);
                getchar();
                printf("Enter Customer Name: ");
                fgets(o.customerName, 50, stdin);
                o.customerName[strcspn(o.customerName, "\n")] = 0; // remove newline
                printf("Enter Food Item: ");
                fgets(o.foodItem, 50, stdin);
                o.foodItem[strcspn(o.foodItem, "\n")] = 0; // remove newline
                enqueue(&q, o);
                break;
            case 2:
                dequeue(&q);
                break;
            case 3:
                displayQueue(&q);
                break;
            case 4:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice!\n");
        }

    } while(choice != 4);

    return 0;
}
