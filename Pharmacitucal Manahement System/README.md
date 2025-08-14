# Pharmaceutical Warehouse System

# Original Author

This project is created and maintained by Selahadin Desalegn.

# Introduction
The Pharmaceutical Warehouse System is a digital system designed to streamline the management and organization of pharmaceutical batches. Its primary objective is to assist pharmacists in efficiently tracking and managing inventory, alleviating the burden of traditional, manual bookkeeping. The system facilitates the logging of new batches, the removal of expired or depleted stock, and the searching of inventory. It also includes a robust logging system for both general activity and issues reported by the user.

## Key Features
-**Batch Management:**
- Add, delete, search for, and display pharmaceutical batches.
-Find batches that are expiring before a specific date.
-Save and load batch data to/from a CSV file.

- **Issue Reporting:**

-Manually report an issue (e.g., temperature discrepancy, damaged product) for a specific batch.

-The system logs these issues to a dedicated file for review.

- **System Monitoring:**

-Start and stop a background monitor that allows for issue reporting.

-All system actions are logged to a central app.log file.

## Problem Statements and Objectives
- **Problem Statements:**

-**Manual Inventory Tracking:** Relying on paper-based methods for managing pharmaceuticals is prone to errors, especially with a large volume of batches.

-**Inefficient Search and Retrieval:** Finding a specific batch or identifying expiring stock can be time-consuming and inefficient.

-**Lack of Audit Trail:** Without a centralized system, it's difficult to maintain a detailed, time-stamped log of all inventory actions and reported issues.

## Objectives:

-**Automate Data Entry:** Provide a user-friendly interface to quickly add, modify, and delete batch information.

-**Improve Search and Retrieval:** Implement an efficient search function and a sorting algorithm to quickly find and organize batches.

-**Create a Robust Logging System:** Log all system activities and reported issues to provide a clear audit trail for quality control and accountability.

## Implementation Details
## 1. Linked List
We implemented a singly linked list to store the data of the pharmaceutical batches. This dynamic data structure is ideal for a system where inventory is constantly changing, allowing for efficient memory management without a fixed size limit. Each node in the list (BatchNode) holds the data for a single batch and a pointer (next) to the subsequent node. The head pointer always references the first node in the list.

## 2. Merge Sort (Divide and Conquer)
To efficiently sort batches by their expiry date, we implemented the merge sort algorithm. This algorithm uses a divide and conquer strategy:

-**Divide:** The linked list is recursively split into two smaller sublists until each list contains only a single node.

-**Conquer:** The smaller, sorted sublists are then merged back together in the correct order.

-**Combine:** A sortedMerge() function handles the merging by comparing the expiry dates of the nodes from the two sublists and linking them sequentially.

This approach is particularly efficient for linked lists and provides a time complexity of O(n log₂n).

## 3. File Handling
The system supports loading and saving batch data using a CSV file format. This allows for data persistence, ensuring that inventory information is not lost when the program closes. It also allows for easy data import and export.

## 4. Concurrency (Multithreading)
The TemperatureMonitor runs on a separate thread from the main program. This is done to ensure that the user interface remains responsive and the user can perform other tasks while the system is "monitoring" in the background, even though the issue reporting is now manual. This is an example of multithreading, which allows a program to perform multiple tasks concurrently.

## How to Run
To run the Pharmaceutical Warehouse System, follow these steps:

## 1.Install GCC or G++ Compiler:
Ensure you have GCC (GNU Compiler Collection) or G++ installed on your system. If not, you can download and install it from the official GNU website.

## 2.Compile the Source Code:
-Open your command prompt or terminal.
-Navigate to the directory containing the source code files.
-Type the following command to compile all the files:
```
g++ main.cpp BatchLinkedList.cpp ListUtils.cpp Logger.cpp Serialization.cpp TemperatureMonitor.cpp -o warehouse
```

## 3,Run the Executable:
Once the compilation is successful, run the executable file generated:
```
./warehouse
```

## Contributor
Nebyu Daniel
