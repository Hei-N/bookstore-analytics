My own first C++ project:

This project is a C++20 console-based bookstore system that analyzes inventory and sales data using structured CSV files.
It allows loading multiple datasets, performing analytics, applying discount rules, and updating stock based on sales records.
The focus of this project is using modern C++ and STL algorithms to process real data efficiently.

Features:
Load multiple inventory files (Classic, Contemporary, Nonfiction)
Search book by ISBN
Search books by author
Sort books by price, title, and year
Calculate total inventory value and stock count
Detect low stock books
Apply tier-based discounts based on sales
Generate bestseller and slow seller reports
Update stock using weekly sales data
Exception handling for invalid inputs and stock issues

Technologies Used:
C++20
STL containers (map, vector)
STL algorithms (sort, accumulate, count_if, copy_if, transform)
File I/O and CSV parsing
Custom exception handling
Multi-file project structure

Compile:
clang++ -std=c++20 main.cpp Book.cpp -o bookstore

Run:
./bookstore
