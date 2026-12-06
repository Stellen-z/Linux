#pragma once

#include <iostream>
#include <pthread.h>
#include "MutexModule.hpp"
#include <filesystem>
#include <fstream>
#include <sstream>
#include <memory>
#include <ctime>
#include <unistd.h>

#define SEP '/'
#define PATH "./"
#define NAME "log.txt"

#define gsep "\r\n"

namespace LogModule
{
    using namespace MutexModule;

    // 1.策略模式
    class LogStrategy
    {
    public:
        virtual void SyncStrategy(const std::string& msg) = 0;
    };

    class ConsoleStrategy : public LogStrategy
    {
    public:
        ConsoleStrategy() {}

        // 输出日志到屏幕上
        virtual void SyncStrategy(const std::string& msg) override
        {
            MutexGuard mutex_guard(_mutex);

            std::cout << msg << std::endl;
        }

        ~ConsoleStrategy() {}

    private:
        Mutex _mutex;
    };

    class FileLogStrategy : public LogStrategy
    {
    public:
        FileLogStrategy(const std::string& path = PATH, const std::string& name = NAME)
            :_path(path), _name(name)
        {
            // C++17 filesystem
            if (std::filesystem::exists(_path))
            {
                return;
            }
            try
            {
                // 创建路径和文件
                std::filesystem::create_directories(_path);
            }
            catch (const std::filesystem::filesystem_error& e)
            {
                std::cerr << e.what() << '\n';
            }

        }

        // 输出到日志文件
        virtual void SyncStrategy(const std::string& msg) override
        {
            MutexGuard mutex_guard(_mutex);
            {
                std::string filename = _path + (_path.back() == SEP ? "" : "/") + _name;
                std::ofstream out(filename.c_str(), std::ios::app);

                if (!out.is_open()) return;

                out << msg << gsep;
                out.close();
            }
        }

        ~FileLogStrategy() {}
    private:
        std::string _path;
        std::string _name;

        Mutex _mutex;
    };

    // [time] [level] [pid] [fifename] [line] [msg]
    enum class LogLevel
    {
        DEBUG,
        INFO,
        WARNING,
        ERROR,
        FATAL
    };

    std::string level_to_str(const LogLevel& level)
    {
        switch (level)
        {
        case LogLevel::DEBUG:
            return "DEBUG";
        case LogLevel::INFO:
            return "INFO";
        case LogLevel::WARNING:
            return "WARNING";
        case LogLevel::ERROR:
            return "ERROR";
        case LogLevel::FATAL:
            return "FATAL";
        default:
            return "UNKOWN";
        }
    }

    std::string GetTimeStamp()
    {
        time_t cur_time = time(nullptr);
        struct tm cur_tm;
        localtime_r(&cur_time, &cur_tm);

        // 1.buffer
        char buffer[128];
        snprintf(buffer, sizeof(buffer), "%4d-%02d-%02d - %02d:%02d:%02d",
            cur_tm.tm_year + 1900,
            cur_tm.tm_mon + 1,
            cur_tm.tm_mday,
            cur_tm.tm_hour,
            cur_tm.tm_min,
            cur_tm.tm_sec);

        return buffer;

        // 2.stringstream
        // std::stringstream ss;
        // int year = cur_tm.tm_year + 1900;
        // int mon = cur_tm.tm_mon + 1;
        // ss << year << "-" << mon << "-" << cur_tm.tm_mday << " " << cur_tm.tm_hour << ":" << cur_tm.tm_min << ":" << cur_tm.tm_sec;

        // return ss.str();                                    

    }

    pid_t GetPid()
    {
        return getpid();
    }

    // 2.日志类
    class Logger
    {
    public:
        Logger()
        {
            // EnableConsoleStrategy();
            EnableFileStrategy();
        }

        void EnableConsoleStrategy()
        {
            _fflush_strategy = std::make_unique<ConsoleStrategy>();
        }

        void EnableFileStrategy()
        {
            _fflush_strategy = std::make_unique<FileLogStrategy>();
        }

        // 一条日志
        class LogMessage
        {
        public:
            LogMessage(LogLevel level, const std::string& src_name, int line_number, Logger& logger)
                :_time(GetTimeStamp()),
                _level(level_to_str(level)),
                _pid(GetPid()),
                _src_name(src_name),
                _line_number(line_number),
                _logger(logger)
            {
                // 格式化左边信息   
                std::stringstream ss;
                ss << "[" << _time << "] "
                    << "[" << _level << "]"
                    << "[" << _pid << "] "
                    << "[" << _src_name << "] "
                    << "[" << _line_number << "] "
                    << "- ";

                _info = ss.str();
            }

            template<class T>
            LogMessage& operator<<(const T& data)
            {
                std::stringstream ss;
                ss << data;

                _info += ss.str();
                return *this;
            }

            ~LogMessage()
            {
                if (_logger._fflush_strategy)
                {
                    // _info += gsep;
                    _logger._fflush_strategy->SyncStrategy(_info);
                }
            }

        private:
            std::string _time;
            std::string _level;
            pid_t _pid;
            std::string _src_name;
            int _line_number;
            std::string _info; // 合并信息

            Logger& _logger;
        };

        LogMessage operator()(LogLevel level, const std::string name, int line)
        {
            return LogMessage(level, name, line, *this);
        }

        ~Logger()
        {
        }

    private:
        std::unique_ptr<LogStrategy> _fflush_strategy;
    };

    Logger logger;

#define LOG(level) logger(level, __FILE__, __LINE__)
#define Enable_Console_Log_Strategy() logger.EnableConsoleStrategy()
#define Enable_File_Log_Strategy() logger.EnableFileStrategy()

}