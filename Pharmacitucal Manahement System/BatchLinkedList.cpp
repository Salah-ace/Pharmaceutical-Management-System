#include "BatchLinkedList.hpp"
#include "TemperatureMonitor.hpp" // Corrected: Include the full header here
#include <iostream>
#include <string>

BatchLinkedList::BatchLinkedList() : head(nullptr), count(0) {
    m_monitor = new TemperatureMonitor(this);
}

BatchLinkedList::~BatchLinkedList() {
    if (m_monitor) {
        m_monitor->stopMonitoring();
        delete m_monitor;
        m_monitor = nullptr;
    }
    BatchNode* current = head;
    while (current != nullptr) {
        BatchNode* next = current->next;
        delete current;
        current = next;
    }
}

void BatchLinkedList::insertBatch(const std::string& id, const std::string& name, int qty, const std::string& date) {
    BatchNode* newNode = new BatchNode(id, name, qty, date);
    newNode->next = head;
    head = newNode;
    count++;
    std::cout << "Batch " << id << " inserted successfully." << std::endl;
    Logger::getInstance().log("Inserted new batch: " + id);
}

void BatchLinkedList::deleteBatch(const std::string& id) {
    BatchNode* temp = head;
    BatchNode* prev = nullptr;

    if (temp != nullptr && temp->batchID == id) {
        head = temp->next;
        delete temp;
        count--;
        std::cout << "Batch " << id << " deleted successfully." << std::endl;
        Logger::getInstance().logWarning("Deleted batch: " + id);
        return;
    }

    while (temp != nullptr && temp->batchID != id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == nullptr) {
        std::cout << "Batch " << id << " not found." << std::endl;
        Logger::getInstance().logError("Failed to delete batch: " + id + " (not found)");
        return;
    }

    prev->next = temp->next;
    delete temp;
    count--;
    std::cout << "Batch " << id << " deleted successfully." << std::endl;
    Logger::getInstance().logWarning("Deleted batch: " + id);
}

BatchNode* BatchLinkedList::searchBatch(const std::string& id) {
    return ListUtils::searchBatchByID(head, id);
}

void BatchLinkedList::traverse(std::function<void(BatchNode*)> func) {
    BatchNode* current = head;
    while (current != nullptr) {
        func(current);
        current = current->next;
    }
}

int BatchLinkedList::getCount() const {
    return count;
}

void BatchLinkedList::sortBatches() {
    head = ListUtils::mergeSort(head);
    Logger::getInstance().log("Sorted batches by expiry date.");
}

void BatchLinkedList::runUI() {
    int choice;
    std::string id, name, date, expiryDateFilter, csvFilename;
    int qty;

    Logger::getInstance().log("Warehouse system started.");

    do {
        std::cout << "\n--- Pharmaceutical Warehouse System ---" << std::endl;
        std::cout << "1. Insert a new batch" << std::endl;
        std::cout << "2. Delete a batch" << std::endl;
        std::cout << "3. Search for a batch by ID" << std::endl;
        std::cout << "4. Display all batches" << std::endl;
        std::cout << "5. Get total number of batches" << std::endl;
        std::cout << "6. Sort batches by expiry date" << std::endl;
        std::cout << "7. Find batches expiring before a specific date" << std::endl;
        std::cout << "8. Save batches to CSV file" << std::endl;
        std::cout << "9. Report an Issue" << std::endl;
        
        if (m_monitor && m_monitor->isRunning()) {
            std::cout << "10. Stop Temperature Monitor" << std::endl;
        } else {
            std::cout << "10. Start Temperature Monitor" << std::endl;
        }
        
        std::cout << "11. Exit" << std::endl;
        std::cout << "Enter your choice: ";
        
        if (!(std::cin >> choice)) {
            std::cout << "Invalid input. Please enter a number." << std::endl;
            Logger::getInstance().logError("Invalid user input. User entered non-numeric value.");
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            choice = 0;
        }

        switch (choice) {
            case 1:
                std::cout << "Enter batch ID: ";
                std::cin >> id;
                std::cout << "Enter product name: ";
                std::cin >> name;
                std::cout << "Enter quantity: ";
                std::cin >> qty;
                std::cout << "Enter expiry date (YYYY-MM-DD): ";
                std::cin >> date;
                insertBatch(id, name, qty, date);
                break;
            case 2:
                std::cout << "Enter batch ID to delete: ";
                std::cin >> id;
                deleteBatch(id);
                break;
            case 3:
                std::cout << "Enter batch ID to search: ";
                std::cin >> id;
                {
                    BatchNode* found = ListUtils::searchBatchByID(head, id);
                    if (found) {
                        std::cout << "Batch found: " << std::endl;
                        std::cout << "  ID: " << found->batchID << std::endl;
                        std::cout << "  Product: " << found->productName << std::endl;
                        std::cout << "  Quantity: " << found->quantity << std::endl;
                        std::cout << "  Expiry Date: " << found->expiryDate << std::endl;
                        Logger::getInstance().log("Successfully searched for batch: " + id);
                    } else {
                        std::cout << "Batch " << id << " not found." << std::endl;
                        Logger::getInstance().logError("Failed to find batch: " + id);
                    }
                }
                break;
            case 4:
                std::cout << "\n--- All Batches ---" << std::endl;
                traverse([](BatchNode* node) {
                    std::cout << "  ID: " << node->batchID << std::endl;
                    std::cout << "  Product: " << node->productName << std::endl;
                    std::cout << "  Quantity: " << node->quantity << std::endl;
                    std::cout << "  Expiry Date: " << node->expiryDate << std::endl;
                    std::cout << "----------------------" << std::endl;
                });
                Logger::getInstance().log("Displayed all batches.");
                break;
            case 5:
                std::cout << "Total number of batches: " << getCount() << std::endl;
                Logger::getInstance().log("Requested total batch count.");
                break;
            case 6:
                sortBatches();
                std::cout << "Batches sorted by expiry date." << std::endl;
                std::cout << "\n--- Sorted Batches ---" << std::endl;
                traverse([](BatchNode* node) {
                    std::cout << "  ID: " << node->batchID << std::endl;
                    std::cout << "  Product: " << node->productName << std::endl;
                    std::cout << "  Quantity: " << node->quantity << std::endl;
                    std::cout << "  Expiry Date: " << node->expiryDate << std::endl;
                    std::cout << "----------------------" << std::endl;
                });
                break;
            case 7:
                std::cout << "Enter expiry date to filter before (YYYY-MM-DD): ";
                std::cin >> expiryDateFilter;
                {
                    BatchNode* expiringBatches = ListUtils::findExpiringBefore(head, expiryDateFilter);
                    if (expiringBatches) {
                        std::cout << "\n--- Batches Expiring Before " << expiryDateFilter << " ---" << std::endl;
                        BatchNode* current = expiringBatches;
                        while (current) {
                            std::cout << "  ID: " << current->batchID << std::endl;
                            std::cout << "  Product: " << current->productName << std::endl;
                            std::cout << "  Quantity: " << current->quantity << std::endl;
                            std::cout << "  Expiry Date: " << current->expiryDate << std::endl;
                            std::cout << "----------------------" << std::endl;
                            BatchNode* temp = current;
                            current = current->next;
                            delete temp;
                        }
                        Logger::getInstance().log("Found batches expiring before: " + expiryDateFilter);
                    } else {
                        std::cout << "No batches found expiring before " << expiryDateFilter << "." << std::endl;
                        Logger::getInstance().logWarning("No batches found expiring before: " + expiryDateFilter);
                    }
                }
                break;
            case 8:
                std::cout << "Enter filename to save as (e.g., batches.csv): ";
                std::cin >> csvFilename;
                if (Serialization::serializeToCsv(head, csvFilename)) {
                    std::cout << "Batches successfully saved to " << csvFilename << std::endl;
                } else {
                    std::cout << "Failed to save batches to file." << std::endl;
                }
                break;
            case 9:
                std::cout << "Enter batch ID to report an issue: ";
                std::cin >> id;
                std::cout << "Enter the issue to report (e.g., Temperature spike, Damaged box): ";
                {
                    std::string reason;
                    std::cin.ignore();
                    std::getline(std::cin, reason);
                    m_monitor->triggerManualReport(id, reason);
                }
                break;
            case 10:
                if (m_monitor && m_monitor->isRunning()) {
                    m_monitor->stopMonitoring();
                } else {
                    m_monitor->startMonitoring();
                }
                break;
            case 11:
                std::cout << "Exiting program. Goodbye!" << std::endl;
                Logger::getInstance().log("Warehouse system shut down.");
                break;
            default:
                std::cout << "Invalid choice. Please try again." << std::endl;
                Logger::getInstance().logError("User entered an invalid menu choice: " + std::to_string(choice));
                break;
        }
    } while (choice != 11);
}