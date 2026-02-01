#pragma once
#include <mutex>
#include <fstream>
#include <string>
#include <ctime>

// Logger Concept
// 로거를 다른 어디에서든 호출할 수 있도록 제작
// mutex 사용하여 쓰레드 간 로그 중첩 방지하였음
// 파일 오픈 후 현제 시간, 로그 메세지 형식으로 로그 저장 및 파일 Close

class Logger
{
public:
    static Logger& Instance()
    {
        static Logger instance;
        return instance;
    }

    void Log(const std::string& msg)
    {
        std::lock_guard<std::mutex> lock(m_mutex);

        m_stream << TimeStamp() << " " << msg << std::endl;
        m_stream.flush();
    }

private:
    Logger()
    {
        char buffer[MAX_PATH] = { 0 };
        GetModuleFileNameA(NULL, buffer, MAX_PATH); 
        std::string exePath(buffer);

        size_t pos = exePath.find_last_of("\\/");
        std::string logPath = exePath.substr(0, pos) + "\\image_blur.log";
        m_stream.open(logPath, std::ios::app);
    }

    ~Logger()
    {
        m_stream.close();
    }

    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

private:
    std::ofstream m_stream;
    std::mutex m_mutex;

    std::string TimeStamp()
    {
        std::time_t t = std::time(nullptr);
        std::tm tm;
        localtime_s(&tm, &t);

        char buf[64];
        std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tm);
        return buf;
    }
};

