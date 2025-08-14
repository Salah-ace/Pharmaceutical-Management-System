#include "Serialization.hpp"
#include "Logger.hpp"

bool Serialization::serializeToCsv(BatchNode* head, const std::string& filename) {
    std::ofstream outputFile(filename);
    
    if (!outputFile.is_open()) {
        Logger::getInstance().logError("Failed to open file for serialization: " + filename);
        return false;
    }

    outputFile << "Batch ID,Product Name,Quantity,Expiry Date" << std::endl;

    BatchNode* current = head;
    while (current != nullptr) {
        outputFile << current->batchID << ","
                   << current->productName << ","
                   << current->quantity << ","
                   << current->expiryDate << std::endl;
        current = current->next;
    }

    outputFile.close();
    Logger::getInstance().log("Successfully serialized batches to " + filename);
    return true;
}