#ifndef TEMPERATUREMONITOR_HPP
#define TEMPERATUREMONITOR_HPP

#include <thread>
#include <atomic>
#include <chrono>
#include <string>
#include "BatchLinkedList.hpp"

class TemperatureMonitor {
public:
    TemperatureMonitor(BatchLinkedList* list);
    ~TemperatureMonitor();

    void startMonitoring();
    void stopMonitoring();
    bool isRunning() const;
    void triggerManualReport(const std::string& batchId, const std::string& reportReason); // Updated method

private:
    void monitoringLoop();
    void generateAndSaveReport(BatchNode* node, const std::string& reason);
    void logToReportFile(const std::string& message);

    std::thread m_monitorThread;
    std::atomic<bool> m_running;
    BatchLinkedList* m_list;
};

#endif // TEMPERATUREMONITOR_HPP