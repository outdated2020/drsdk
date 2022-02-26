#ifndef _AUTO_BUFFER_H_
#define _AUTO_BUFFER_H_
#include <string>
#include <algorithm>
#ifdef _WIN32
#include <Windows.h>
#include <cmath>
#else
#endif // _WIN32

class AutoBuffer
{
public:
	AutoBuffer();
	virtual ~AutoBuffer();
public:
	int32_t Read(uint8_t* pData, int32_t size);
	int32_t Write(const uint8_t* pData, int32_t size);
	int32_t Write(const std::string& data);
	bool Insert(const uint8_t* pData, int32_t size);
	bool Insert(const std::string& data);
	size_t Find(const uint8_t* pStr, int32_t pos = 0);
	void Copy(AutoBuffer &buf);
	int32_t Remove(int32_t size);
	const uint8_t* GetBuffer(int32_t pos = 0);
	int32_t GetBufferLen();
	void Clear();
protected:
	int32_t ReallocateBuffer(int32_t size);
	int32_t DeallocateBuffer(int32_t size);
	int32_t GetMemSize();
private:
	uint8_t* m_beginPtr;
	uint8_t* m_endPtr;
	int32_t  m_size;
};

#endif