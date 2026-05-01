#pragma once 
#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <fstream>
#include <mutex>
#include <string>
#include <chrono>
#include <iomanip>
#include <sstream>

class Logger {


public:
    enum class LoggerLevel {
        DEBUG,
        INFO,
        WARNING,
        ERROR
    };

    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    static Logger* getInstance() {
        std::lock_guard<std::mutex> lock(mutex);
        if (instance == nullptr) {
            instance = new Logger();
        }
        return instance;
    }

    void setLevel(LoggerLevel level) {
        currentLevel = level;
    }

    void log(LoggerLevel level, const std::string& message) {
        if (level < currentLevel) return;

        std::lock_guard<std::mutex> lock(mutex);
        std::string timestamp = getCurrentTimestamp();
        std::string levelStr = levelToString(level);

        std::string logMessage = "[" + timestamp + "] [" + levelStr + "] " + message;

        if (logFile.is_open()) {
            logFile << logMessage << std::endl;
            logFile.flush();
        }

        // Also print to console for important messages
        if (level == LoggerLevel::ERROR || level == LoggerLevel::WARNING) {
            std::cerr << logMessage << std::endl;
        }
    }

    void debug(const std::string& message) { log(LoggerLevel::DEBUG, message); }
    void info(const std::string& message) { log(LoggerLevel::INFO, message); }
    void warning(const std::string& message) { log(LoggerLevel::WARNING, message); }
    void error(const std::string& message) { log(LoggerLevel::ERROR, message); }
private:
    static Logger* instance;
    static std::mutex mutex;
    std::ofstream logFile;
    LoggerLevel currentLevel;

    Logger() : currentLevel(LoggerLevel::INFO) {
        logFile.open("application.log", std::ios::app);
    }

    ~Logger() {
        if (logFile.is_open()) {
            logFile.close();
        }
    }
private:
    std::string getCurrentTimestamp() {
        auto now = std::chrono::system_clock::now();
        auto in_time_t = std::chrono::system_clock::to_time_t(now);

        std::stringstream ss;
        std::tm tm_time;
        localtime_s(&tm_time, &in_time_t);
        ss << std::put_time(&tm_time, "%Y-%m-%d %H:%M:%S");

        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            now.time_since_epoch()
        ) % 1000;

        ss << '.' << std::setfill('0') << std::setw(3) << ms.count();
        return ss.str();
    }

    std::string levelToString(LoggerLevel level) {
        switch (level) {
        case LoggerLevel::DEBUG:   return "DEBUG";
        case LoggerLevel::INFO:    return "INFO";
        case LoggerLevel::WARNING: return "WARNING";
        case LoggerLevel::ERROR:   return "ERROR";
        default:                   return "UNKNOWN";
        }
    }
};

// Initialize static members
Logger* Logger::instance = nullptr;
std::mutex Logger::mutex;
