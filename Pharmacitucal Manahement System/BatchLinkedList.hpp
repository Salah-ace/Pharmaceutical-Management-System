#ifndef BATCHLINKEDLIST_HPP
#define BATCHLINKEDLIST_HPP

#include "BatchNode.hpp"
#include "ListUtils.hpp"
#include "Logger.hpp"
#include "Serialization.hpp"

// Forward declaration to avoid circular dependency
class TemperatureMonitor;

#include <functional>
#include <string>

class BatchLinkedList {
private:
    BatchNode* head;
    int count;
    TemperatureMonitor* m_monitor;
    
public:
    BatchLinkedList();
    ~BatchLinkedList();

    void insertBatch(const std::string& id, const std::string& name, int qty, const std::string& date);
    void deleteBatch(const std::string& id);
    BatchNode* searchBatch(const std::string& id);
    void traverse(std::function<void(BatchNode*)> func);
    int getCount() const;

    void sortBatches();

    void runUI();
};

#endif 