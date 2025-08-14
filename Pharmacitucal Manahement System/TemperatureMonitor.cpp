#include "TemperatureMonitor.hpp"
#include "Logger.hpp"
#include "BatchLinkedList.hpp"
#include <fstream>
#include <chrono>
#include <ctime>
#include <iomanip>

TemperatureMonitor::TemperatureMonitor(BatchLinkedList* list)
    : m_running(false), m_list(list) {}

TemperatureMonitor::~TemperatureMonitor() {
    stopMonitoring();
}

void TemperatureMonitor::monitoringLoop() {
    while (m_running) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}

void TemperatureMonitor::startMonitoring() {
    if (!m_running) {
        m_running = true;
        logToReportFile("Temperature monitor thread started.");
        m_monitorThread = std::thread(&TemperatureMonitor::monitoringLoop, this);
    }
}

void TemperatureMonitor::stopMonitoring() {
    if (m_running) {
        m_running = false;
        if (m_monitorThread.joinable()) {
            m_monitorThread.join();
        }
        logToReportFile("Temperature monitor thread stopped.");
    }
}

bool TemperatureMonitor::isRunning() const {
    return m_running;
}

void TemperatureMonitor::triggerManualReport(const std::string& batchId, const std::string& reportReason) {
    if (!m_running) {
        Logger::getInstance().logError("Cannot trigger a report. Temperature monitor is not running.");
        return;
    }
    
    BatchNode* foundNode = m_list->searchBatch(batchId);
    if (foundNode) {
        generateAndSaveReport(foundNode, reportReason);
        Logger::getInstance().logError("Issue reported for batch " + batchId + " by user. Reason: " + reportReason);
    } else {
        Logger::getInstance().logWarning("Failed to report issue. Batch ID " + batchId + " not found.");
    }
}

void TemperatureMonitor::generateAndSaveReport(BatchNode* node, const std::string& reason) {
    auto now = std::chrono::system_clock::now();
    auto in_time_t = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss;
    ss << std::put_time(std::localtime(&in_time_t), "%Y-%m-%d %H:%M:%S");
    
    std::ofstream reportFile("issue_reports.log", std::ios::app);
    if (reportFile.is_open()) {
        reportFile << "--- Issue Report ---" << std::endl;
        reportFile << "Timestamp: " << ss.str() << std::endl;
        reportFile << "Batch ID: " << node->batchID << std::endl;
        reportFile << "Product Name: " << node->productName << std::endl;
        reportFile << "Issue: " << reason << std::endl;
        reportFile << "--------------------------" << std::endl;
        reportFile.close();
    }
}

void TemperatureMonitor::logToReportFile(const std::string& message) {
    auto now = std::chrono::system_clock::now();
    auto in_time_t = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss;
    ss << std::put_time(std::localtime(&in_time_t), "%Y-%m-%d %H:%M:%S");

    std::ofstream reportFile("issue_reports.log", std::ios::app);
    if (reportFile.is_open()) {
        reportFile << "[" << ss.str() << "] " << message << std::endl;
        reportFile.close();
    }
}