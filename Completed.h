#ifndef COMPLETED_H
#define COMPLETED_H

#include <iostream>
#include <iomanip>
#include <string>
#include "Queue.h"
using namespace std;

// ===== COMPLETED ORDERS MODULE =====
// A fixed array stores records of orders that have been processed.

const int MAX_COMPLETED_RECORDS = 50;

struct CompletedRecord {
    int orderID;
    int productID;
    string productName;
    int quantity;
};

bool addCompletedRecord(CompletedRecord records[], int &completedCount,
                        Order order, string productName) {
    if (completedCount == MAX_COMPLETED_RECORDS) {
        return false;
    }

    records[completedCount].orderID = order.orderID;
    records[completedCount].productID = order.productID;
    records[completedCount].productName = productName;
    records[completedCount].quantity = order.quantity;
    completedCount++;
    return true;
}

void displayCompletedOrders(CompletedRecord records[], int completedCount) {
    if (completedCount == 0) {
        cout << "\nNo completed orders yet.\n";
        return;
    }

    cout << "\n========== COMPLETED ORDERS ==========\n";
    cout << left << setw(12) << "Order ID"
         << setw(14) << "Product ID"
         << setw(14) << "Product"
         << setw(10) << "Quantity" << "\n";

    for (int i = 0; i < completedCount; i++) {
        cout << left << setw(12) << records[i].orderID
             << setw(14) << records[i].productID
             << setw(14) << records[i].productName
             << setw(10) << records[i].quantity << "\n";
    }
}

#endif
