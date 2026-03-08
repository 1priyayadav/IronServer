#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include <mutex>
#include <fstream>
#include <iostream>
#include <iomanip>

class Logger {
public:
    // Singleton pattern
    static Logger& getInstance();

    // Prevent copy and assignment
    Logger(const Logger&) = delete;
    void operator=(const Logger&) = delete;

    void log(const std::string& message);
    void log(const std::string& ip, const std::string& method, const std::string& resource, int status);

private:
    Logger();
    ~Logger();
    
    std::string getCurrentTime();

    std::ofstream logFile;
    std::mutex logMutex;
};

// Convenience MACRO for general logging
#define LOG(msg) Logger::getInstance().log(msg)
#define LOG_REQUEST(ip, method, resource, status) Logger::getInstance().log(ip, method, resource, status)

#endif // LOGGER_H
