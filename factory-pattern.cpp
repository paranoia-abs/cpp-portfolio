#include <iostream>
#include <fstream>
#include <memory>
#include <string>


class Logger {
public:
    virtual ~Logger() = default;
    
    virtual void log(const std::string& msg) = 0;
};

class ConsoleLogger : public Logger {
public:
    void log(const std::string& msg) override {
        std::cout << "[CONSOLE] " << msg << std::endl;
    }
};

class FileLogger : public Logger {
private:
    std::string filename_;
    std::ofstream file_;
    
public:
    FileLogger(const std::string& filename) : filename_(filename) {
        file_.open(filename, std::ios::app);
    }
    
    ~FileLogger() {
        if (file_.is_open()) {
            file_.close();
        }
    }
    
    void log(const std::string& msg) override {
        if (file_.is_open()) {
            file_ << "[FILE] " << msg << std::endl;
        }
    }
};


class NullLogger : public Logger {
public:
    void log(const std::string& msg) override {
        (void)msg;
    }
};

class LoggerFactory {
public:
    virtual ~LoggerFactory() = default;
    
    virtual std::unique_ptr<Logger> createLogger() = 0;
};

class ConsoleLoggerFactory : public LoggerFactory {
public:
    std::unique_ptr<Logger> createLogger() override {
        return std::make_unique<ConsoleLogger>();
    }
};

class FileLoggerFactory : public LoggerFactory {
private:
    std::string filename_;
    
public:
    FileLoggerFactory(const std::string& filename) : filename_(filename) {}
    
    std::unique_ptr<Logger> createLogger() override {
        return std::make_unique<FileLogger>(filename_);
    }
};

class NullLoggerFactory : public LoggerFactory {
public:
    std::unique_ptr<Logger> createLogger() override {
        return std::make_unique<NullLogger>();
    }
};

class Application {
private:
    std::unique_ptr<LoggerFactory> factory_;
    std::unique_ptr<Logger> logger_;
    
public:
    Application(std::unique_ptr<LoggerFactory> factory) 
        : factory_(std::move(factory)) {
        logger_ = factory_->createLogger();
    }
    
    void run() {
        logger_->log("Application started");
        logger_->log("Processing data...");
        logger_->log("Application finished");
    }
};

int main() {
    std::cout << "Test 1: Console Logger" << std::endl;
    {
        auto consoleApp = std::make_unique<Application>(
            std::make_unique<ConsoleLoggerFactory>()
        );
        consoleApp->run();
    }
    
    std::cout << "\nTest 2: File Logger" << std::endl;
    {
        auto fileApp = std::make_unique<Application>(
            std::make_unique<FileLoggerFactory>("log.txt")
        );
        fileApp->run();
        std::cout << "Check file" << std::endl;
    }
    
    std::cout << "\nTest 3: Null Logger" << std::endl;
    {
        auto nullApp = std::make_unique<Application>(
            std::make_unique<NullLoggerFactory>()
        );
        nullApp->run();
        std::cout << "NullLogger produced no output" << std::endl;
    }
    
    return 0;
}