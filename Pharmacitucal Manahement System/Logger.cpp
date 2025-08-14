#include "Logger.hpp"
#include <iostream>

std::string Logger::getCurrentTime() {
    auto now = std::chrono::system_clock::now();
    auto in_time_t = std::chrono::system_clock::to_time_t(now);
    
    std::stringstream ss;
    ss << std::put_time(std::localtime(&in_time_t), "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

void Logger::writeToFile(LogType type, const std::string& message) {
    std::lock_guard<std::mutex> lock(m_mutex);

    std::ofstream logFile(logFileName, std::ios::app);
    if (!logFile.is_open()) {
        std::cerr << "Error: Unable to open log file for writing." << std::endl;
        return;
    }

    std::string typeString;
    switch (type) {
        case LogType::INFO:
            typeString = "INFO";
            break;
        case LogType::WARNING:
            typeString = "WARNING";
            break;
        case LogType::ERROR:
            typeString = "ERROR";
            break;
    }

    logFile << "[" << getCurrentTime() << "] [" << typeString << "] " << message << std::endl;
    logFile.close();
}

void Logger::log(const std::string& message) {
    writeToFile(LogType::INFO, message);
}

void Logger::logWarning(const std::string& message) {
    writeToFile(LogType::WARNING, message);
}

void Logger::logError(const std::string& message) {
    writeToFile(LogType::ERROR, message);
}