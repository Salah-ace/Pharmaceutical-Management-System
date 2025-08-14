#ifndef LISTUTILS_HPP
#define LISTUTILS_HPP

#include "BatchNode.hpp"
#include <string>

class ListUtils {
public:
    static BatchNode* searchBatchByID(BatchNode* head, const std::string& id);
    static BatchNode* findExpiringBefore(BatchNode* head, const std::string& date);
    static BatchNode* mergeSort(BatchNode* head);

private:
    static BatchNode* getMiddle(BatchNode* head);
    static BatchNode* sortedMerge(BatchNode* a, BatchNode* b);
};

#endif // LISTUTILS_HPP