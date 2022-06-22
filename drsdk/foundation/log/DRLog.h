#ifndef DRSDK_LOG_H
#define DRSDK_LOG_H

#include <iostream>
#include <string>
#include <stdarg.h>
#include <mutex>
#include <atomic>
#include "DRBlockQueue.h"

#define LOG_LEVEL_DEBUG		0 
#define LOG_LEVEL_INFO		1
#define LOG_LEVEL_WARN		2
#define LOG_LEVEL_ERROR		3
#define LOG_LEVEL_FATAL		4

namespace drsdk {
    class DRLog
    {
    public:
        static DRLog* get_instance()
        {
            static DRLog instance;
            return &instance;
        }

        static void flush_log_thread(void* args)
        {
            DRLog::get_instance()->async_write_log();
        }

        bool init(const char* file_name, int close_log, int console_log = LOG_LEVEL_INFO, int max_log_size = 10 * 1024 * 1024, int log_buf_size = 8192, int split_lines = 5000000, int max_queue_size = 0);

        void write_log(int level, const char* format, ...);

        void flush(void);

    private:
        DRLog();
        virtual ~DRLog();
        void async_write_log()
        {
            std::string single_log;
            //从阻塞队列中取出一个日志string，写入文件
            while (m_log_queue->pop(single_log, 1))
            {
                m_mutex.lock();
                fputs(single_log.c_str(), m_fp);
                m_mutex.unlock();
            }
        }

    private:
        bool m_is_init_ok;
        char dir_name[128]; //路径名
        char log_name[128]; //log文件名
        int m_split_lines;  //日志最大行数
        int m_log_buf_size; //日志缓冲区大小
        std::atomic<long long> m_count;  //日志行数记录
        int m_today;        //因为按天分类,记录当前时间是那一天
        FILE* m_fp;         //打开log的文件指针
        char* m_buf;
        block_queue<std::string>* m_log_queue; //阻塞队列
        bool m_is_async;                  //是否同步标志位
        std::mutex m_mutex;
        int m_close_log; //关闭日志
		int m_console_log;//控制台日志
    };

#define LOG_DEBUG(format, ...) do {DRLog::get_instance()->write_log(LOG_LEVEL_DEBUG, "[%s:%d]: " format, __FUNCTION__, __LINE__, ##__VA_ARGS__); DRLog::get_instance()->flush();}while(0);
#define LOG_INFO(format, ...)  do {DRLog::get_instance()->write_log(LOG_LEVEL_INFO,  "[%s:%d]: " format, __FUNCTION__, __LINE__, ##__VA_ARGS__); DRLog::get_instance()->flush();}while(0);
#define LOG_WARN(format, ...)  do {DRLog::get_instance()->write_log(LOG_LEVEL_WARN,  "[%s:%d]: " format, __FUNCTION__, __LINE__, ##__VA_ARGS__); DRLog::get_instance()->flush();}while(0);
#define LOG_ERROR(format, ...) do {DRLog::get_instance()->write_log(LOG_LEVEL_ERROR, "[%s:%d]: " format, __FUNCTION__, __LINE__, ##__VA_ARGS__); DRLog::get_instance()->flush();}while(0);

}

#endif //!DRSDK_LOG_H 

