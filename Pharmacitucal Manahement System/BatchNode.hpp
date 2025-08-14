#ifndef BATCHNODE_HPP
#define BATCHNODE_HPP

#include <iostream>
#include <string>

struct BatchNode {
    std::string batchID;
    std::string productName;
    int quantity;
    std::string expiryDate;
    BatchNode* next;

    BatchNode(const std::string& id, const std::string& name, int qty, const std::string& date)
        : batchID(id), productName(name), quantity(qty), expiryDate(date), next(nullptr) {}
};

#endif // BATCHNODE_HPP