#include <string.h>
#include <time.h>
#include <sys/timeb.h>
#include <stdarg.h>
#include "DRLog.h"
#include <thread>
#if defined(WIN32)
#include <windows.h>
#include <debugapi.h>
#endif

namespace drsdk {

    DRLog::DRLog() :dir_name(""), log_name(""), m_split_lines(0), m_log_buf_size(0), m_count(0), m_today(0), m_fp(nullptr),
        m_buf(nullptr), m_log_queue(nullptr), m_is_async(false)
    {
    }

    DRLog::~DRLog()
    {
		if (m_log_queue)
		{
			delete m_log_queue;
		}

		if (m_buf)
		{
			delete[]m_buf;
		}

		if (m_fp)
		{
			fclose(m_fp);
		}
    }
    //异步需要设置阻塞队列的长度，同步不需要设置
    bool DRLog::init(const std::string &file_name, int log_buf_size, int split_lines, int max_queue_size)
    {
        if (file_name.empty())
        {
            return false;
        }

        //如果设置了max_queue_size,则设置为异步
        if (max_queue_size)
        {
            m_is_async = true;
            m_log_queue = new block_queue<std::string>(max_queue_size);
            //flush_log_thread为回调函数,这里表示创建线程异步写日志
            std::thread(flush_log_thread, nullptr).detach();
        }

		if (log_buf_size)
		{
            m_log_buf_size = log_buf_size;
		}
        m_buf = new char[m_log_buf_size];
        memset(m_buf, '\0', m_log_buf_size);
        m_split_lines = split_lines;

        time_t t = time(NULL);
        struct tm* sys_tm = localtime(&t);
        struct tm my_tm = *sys_tm;
		free(sys_tm);

        size_t pos = file_name.find_last_of('/');
        char log_full_name[256] = { 0 };

        if (pos == std::string::npos)
        {
            snprintf(log_full_name, UINT8_MAX, "%d_%02d_%02d_%s", my_tm.tm_year + 1900, my_tm.tm_mon + 1, my_tm.tm_mday, file_name.data());
        }
        else
        {
			log_name = file_name.substr(pos + 1);
			dir_name = file_name.substr(0, pos + 1);
            snprintf(log_full_name, UINT8_MAX, "%s%d_%02d_%02d_%s", dir_name.data(), my_tm.tm_year + 1900, my_tm.tm_mon + 1, my_tm.tm_mday, log_name.data());
        }

        m_today = my_tm.tm_mday;

        m_fp = fopen(log_full_name, "a");
        if (!m_fp)
        {
            return false;
        }
        return true;
    }

	void DRLog::write_log(int level, const char* format, ...)
	{
		timeb timer;
		ftime(&timer);
		struct tm* sysTime = localtime(&timer.time);
		struct tm my_tm = *sysTime;
		//free(sysTime);
		char s[16] = {0};
		switch (level)
		{
		case 0:
			strcpy(s, "[debug]:");
			break;
		case 1:
			strcpy(s, "[info]:");
			break;
		case 2:
			strcpy(s, "[warn]:");
			break;
		case 3:
			strcpy(s, "[erro]:");
			break;
		default:
			strcpy(s, "[info]:");
			break;
		}
		//写入一个log，对m_count++, m_split_lines最大行数
		m_count++;

		if (m_today != my_tm.tm_mday || m_count % m_split_lines == 0) //everyday log
		{
			char new_log[256] = { 0 };
			char tail[16] = { 0 };

			snprintf(tail, 16, "%d_%02d_%02d_", my_tm.tm_year + 1900, my_tm.tm_mon + 1, my_tm.tm_mday);

			if (m_today != my_tm.tm_mday)
			{
				snprintf(new_log, UINT8_MAX, "%s%s%s", dir_name.data(), tail, log_name.data());
				m_today = my_tm.tm_mday;
				m_count = 0;
			}
			else
			{
				snprintf(new_log, UINT8_MAX, "%s%s%s.%lld", dir_name.data(), tail, log_name.data(), m_count / m_split_lines);
			}
			std::unique_lock<std::mutex> lock(m_mutex);
			fflush(m_fp);
			fclose(m_fp);
			m_fp = fopen(new_log, "a");
		}

		va_list valst;
		va_start(valst, format);

		std::unique_lock<std::mutex> lock(m_mutex);
		//写入的具体时间内容格式
		int n = snprintf(m_buf, 48, "%d-%02d-%02d %02d:%02d:%02d%06d %s ",
			my_tm.tm_year + 1900, my_tm.tm_mon + 1, my_tm.tm_mday,
			my_tm.tm_hour, my_tm.tm_min, my_tm.tm_sec, timer.millitm, s);

		int m = vsnprintf(m_buf + n, m_log_buf_size - 1, format, valst);
		m_buf[n + m] = '\n';
		m_buf[n + m + 1] = '\0';

#if defined(WIN32)
		OutputDebugStringA(m_buf);
#endif

		if (m_is_async && !m_log_queue->full())
		{
			m_log_queue->push(m_buf);
		}
		else
		{
			fputs(m_buf, m_fp);
		}

		va_end(valst);
	}

	void DRLog::flush(void)
	{
		std::unique_lock<std::mutex> lock(m_mutex);
		//强制刷新写入流缓冲区
		fflush(m_fp);
	}
}
