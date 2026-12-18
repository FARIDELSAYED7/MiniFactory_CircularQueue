#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
#include <iomanip>
using namespace std;

// ===== QUEUE MODULE =====
// The queue stores production orders and follows FIFO:
// First In, First Out.

const int MAX_PENDING_ORDERS = 20;

struct Order {
    int orderID;
    int productID;
    int quantity;
};

// Circular Queue data structure using a fixed array.
struct CircularQueue {
    Order items[MAX_PENDING_ORDERS];
    int front;
    int rear;
    int count;
};

void initializeQueue(CircularQueue &q) {
    q.front = 0;
    q.rear = -1;
    q.count = 0;
}

bool isQueueEmpty(CircularQueue &q) {
    return q.count == 0;
}

bool isQueueFull(CircularQueue &q) {
    return q.count == MAX_PENDING_ORDERS;
}

// Add a new order at the rear of the circular queue.
bool enqueue(CircularQueue &q, Order newOrder) {
    if (isQueueFull(q)) {
        return false;
    }

    q.rear = (q.rear + 1) % MAX_PENDING_ORDERS;
    q.items[q.rear] = newOrder;
    q.count++;
    return true;
}

// Remove the oldest order from the front of the circular queue.
bool dequeue(CircularQueue &q, Order &removedOrder) {
    if (isQueueEmpty(q)) {
        return false;
    }

    removedOrder = q.items[q.front];
    q.front = (q.front + 1) % MAX_PENDING_ORDERS;
    q.count--;

    // Reset indexes when the queue becomes empty.
    if (q.count == 0) {
        q.front = 0;
        q.rear = -1;
    }

    return true;
}

void displayPendingOrders(CircularQueue &q) {
    if (isQueueEmpty(q)) {
        cout << "\nThere are no pending orders.\n";
        return;
    }

    cout << "\n========== PENDING ORDERS (FIFO) ==========\n";
    cout << left << setw(12) << "Order ID"
         << setw(14) << "Product ID"
         << setw(10) << "Quantity" << "\n";

    // Start at front and move around the circular array.
    for (int i = 0; i < q.count; i++) {
        int index = (q.front + i) % MAX_PENDING_ORDERS;
        cout << left << setw(12) << q.items[index].orderID
             << setw(14) << q.items[index].productID
             << setw(10) << q.items[index].quantity << "\n";
    }
}

#endif
