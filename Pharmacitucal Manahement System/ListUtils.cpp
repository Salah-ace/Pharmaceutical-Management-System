#include "ListUtils.hpp"
#include <iostream>

BatchNode* ListUtils::searchBatchByID(BatchNode* head, const std::string& id) {
    BatchNode* current = head;
    while (current != nullptr) {
        if (current->batchID == id) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

BatchNode* ListUtils::findExpiringBefore(BatchNode* head, const std::string& date) {
    BatchNode* newHead = nullptr;
    BatchNode* tail = nullptr;
    BatchNode* current = head;

    while (current != nullptr) {
        if (current->expiryDate < date) {
            BatchNode* newNode = new BatchNode(current->batchID, current->productName, current->quantity, current->expiryDate);
            if (newHead == nullptr) {
                newHead = newNode;
                tail = newNode;
            } else {
                tail->next = newNode;
                tail = newNode;
            }
        }
        current = current->next;
    }
    return newHead;
}

BatchNode* ListUtils::getMiddle(BatchNode* head) {
    if (head == nullptr) {
        return head;
    }
    BatchNode* slow = head;
    BatchNode* fast = head->next;

    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

BatchNode* ListUtils::sortedMerge(BatchNode* a, BatchNode* b) {
    BatchNode* result = nullptr;

    if (a == nullptr) return b;
    if (b == nullptr) return a;

    if (a->expiryDate <= b->expiryDate) {
        result = a;
        result->next = sortedMerge(a->next, b);
    } else {
        result = b;
        result->next = sortedMerge(a, b->next);
    }
    return result;
}

BatchNode* ListUtils::mergeSort(BatchNode* h) {
    if (h == nullptr || h->next == nullptr) {
        return h;
    }

    BatchNode* middle = getMiddle(h);
    BatchNode* nextOfMiddle = middle->next;
    middle->next = nullptr;

    BatchNode* left = mergeSort(h);
    BatchNode* right = mergeSort(nextOfMiddle);

    return sortedMerge(left, right);
}