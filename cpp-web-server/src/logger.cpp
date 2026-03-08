#include "logger.h"
#include <chrono>
#include <ctime>

Logger& Logger::getInstance() {
    static Logger instance;
    return instance;
}

Logger::Logger() {
    logFile.open("logs/server.log", std::ios::app);
    if (!logFile.is_open()) {
        std::cerr << "Failed to open logs/server.log" << std::endl;
    }
}

Logger::~Logger() {
    if (logFile.is_open()) {
        logFile.close();
    }
}

std::string Logger::getCurrentTime() {
    auto now = std::chrono::system_clock::now();
    std::time_t in_time_t = std::chrono::system_clock::to_time_t(now);

    char buf[100];
    struct tm timeinfo;
#if defined(_WIN32)
    localtime_s(&timeinfo, &in_time_t);
#else
    localtime_r(&in_time_t, &timeinfo);
#endif    

    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &timeinfo);
    return std::string(buf);
}

void Logger::log(const std::string& message) {
    std::lock_guard<std::mutex> guard(logMutex);
    std::string timeStr = getCurrentTime();
    
    // Log to console
    std::cout << "[" << timeStr << "] " << message << std::endl;
    
    // Log to file
    if (logFile.is_open()) {
        logFile << "[" << timeStr << "] " << message << std::endl;
    }
}

void Logger::log(const std::string& ip, const std::string& method, const std::string& resource, int status) {
    std::lock_guard<std::mutex> guard(logMutex);
    std::string timeStr = getCurrentTime();
    
    // Log format requested: [2026-03-09 10:45:21] 127.0.0.1 GET /index.html 200
    std::string logEntry = "[" + timeStr + "] " + ip + " " + method + " " + resource + " " + std::to_string(status);
    
    std::cout << logEntry << std::endl;
    
    if (logFile.is_open()) {
        logFile << logEntry << std::endl;
    }
}
