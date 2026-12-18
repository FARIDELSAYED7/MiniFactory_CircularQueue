MINI FACTORY – CIRCULAR QUEUE VERSION

Files:
- main.cpp
- Queue.h
- Products.h
- Completed.h
- PROJECT_FLOW.md (complete project explanation)

Compile on macOS / Linux:
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o MiniFactory

Run:
./MiniFactory

This version uses:
- Circular Queue (fixed array) for pending orders
- Fixed array for products and production totals
- Fixed array for completed order records
- Linear Search by Product ID
- Selection Sort by total produced quantity

No Linked List is needed for the listed Mini Factory requirements.
