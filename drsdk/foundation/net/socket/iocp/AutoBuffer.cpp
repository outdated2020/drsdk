#include "AutoBuffer.h"
#include "string.h"

#ifdef _WIN32
#define BUFFER_ALLOC(ptr, size, type)\
{\
	ptr = (type*)VirtualAlloc(nullptr, newSize, MEM_COMMIT, PAGE_READWRITE);\
}
#define BUFFER_RELEASE(ptr)\
{\
	VirtualFree(ptr, 0, MEM_RELEASE);\
	ptr = nullptr;\
}
#else
#define BUFFER_ALLOC(ptr, size, type)\
{\
	ptr = new type[size];\
}
#define BUFFER_RELEASE(ptr)\
{\
	delete [] ptr;\
	ptr = nullptr;\
}
#endif

#define DEFAULT_ALLOC_SIZE 1024

AutoBuffer::AutoBuffer()
	: m_beginPtr(nullptr)
	, m_endPtr(nullptr)
	, m_size(0)
{
}

AutoBuffer::~AutoBuffer()
{
	if (m_beginPtr)
	{
		BUFFER_RELEASE(m_beginPtr);
	}
}

int32_t AutoBuffer::Read(uint8_t* pData, int32_t size)
{
	int32_t resSize = size;
	if (resSize > GetMemSize())
	{
		return 0;
	}
	if (resSize > GetBufferLen())
	{
		resSize = GetBufferLen();
	}
	if (0 != resSize)
	{
		memcpy(pData, m_beginPtr, resSize);
		memmove(m_beginPtr, m_beginPtr + resSize, GetMemSize() - resSize);
		m_endPtr -= resSize;
	}
	DeallocateBuffer(GetBufferLen());
	return resSize;
}

int32_t AutoBuffer::Write(const uint8_t* pData, int32_t size)
{
	ReallocateBuffer(size + GetBufferLen());
	memcpy(m_endPtr, pData, size);
	m_endPtr += size;
	return size;
}

int32_t AutoBuffer::Write(const std::string& data)
{
	return Write((const uint8_t*)data.c_str(), static_cast<int32_t>(data.size()));
}

bool AutoBuffer::Insert(const uint8_t* pData, int32_t size)
{
	ReallocateBuffer(size + GetBufferLen());
	memmove(m_beginPtr + size, m_beginPtr, GetMemSize() - size);
	memcpy(m_endPtr, pData, size);
	m_endPtr += size;
	return size;
}

bool AutoBuffer::Insert(const std::string& data)
{
	return Insert((const uint8_t*)data.c_str(), static_cast<int32_t>(data.size()));
}

size_t AutoBuffer::Find(const uint8_t* pStr, int32_t pos)
{
	if (pos > GetBufferLen())
	{
		return -1;
	}
	uint8_t* strPtr = (uint8_t*)strstr((char*)(m_beginPtr + pos), (char*)pStr);
	size_t offset = -1;
	if (strPtr)
	{
		offset = (strPtr - m_beginPtr) + strlen((char*)pStr);
	}
	return offset;
}

void AutoBuffer::Copy(AutoBuffer &buf)
{
	int32_t size = buf.GetMemSize();
	int32_t len = buf.GetBufferLen();
	Clear();
	ReallocateBuffer(len);
	m_endPtr = m_beginPtr + len;
	memcpy(m_beginPtr, buf.GetBuffer(), len);
}

int32_t AutoBuffer::Remove(int32_t size)
{
	int32_t resSize = size;
	if (resSize > GetMemSize())
	{
		return 0;
	}
	if (resSize > GetBufferLen())
	{
		resSize = GetBufferLen();
	}
	if (resSize > 0)
	{
		memcpy(m_beginPtr, m_beginPtr + resSize, GetMemSize() - resSize);
		m_endPtr -= resSize;
	}
	DeallocateBuffer(GetBufferLen());
	return resSize;
}

const uint8_t* AutoBuffer::GetBuffer(int32_t pos)
{
	if (pos > GetBufferLen())
	{
		return nullptr;
	}
	return m_beginPtr + pos;
}

int32_t AutoBuffer::GetBufferLen()
{
	if (nullptr == m_beginPtr)
	{
		return 0;
	}
	return static_cast<int32_t>(m_endPtr - m_beginPtr);
}

void AutoBuffer::Clear()
{
	m_endPtr = m_beginPtr;
	DeallocateBuffer(DEFAULT_ALLOC_SIZE);
}

int32_t AutoBuffer::ReallocateBuffer(int32_t size)
{
	if (size < GetMemSize())
	{
		return 0;
	}
	int32_t newSize = (int32_t)std::ceil(size / 1024.0)  << 9;
	uint8_t* pNewBuffer = nullptr;
	BUFFER_ALLOC(pNewBuffer, newSize, uint8_t);
	if (pNewBuffer)
	{
		int32_t bufferLen = GetBufferLen();
		if (m_beginPtr)
		{
			memcpy(pNewBuffer, m_beginPtr, bufferLen);
			BUFFER_RELEASE(m_beginPtr);
		}
		m_beginPtr = pNewBuffer;
		m_endPtr = m_beginPtr + bufferLen;
		m_size = newSize;
	}
	return m_size;
}

int32_t AutoBuffer::DeallocateBuffer(int32_t size)
{
	if (size < GetBufferLen())
	{
		return 0;
	}
	int32_t newSize = (int32_t)std::ceil(size / 1024.0) << 9;
	if (newSize < GetMemSize())
	{
		return 0;
	}
	uint8_t* pNewBuffer = nullptr;
	BUFFER_ALLOC(pNewBuffer, newSize, uint8_t);
	if (pNewBuffer)
	{
		int32_t bufferLen = GetBufferLen();
		if (m_beginPtr)
		{
			memcpy(pNewBuffer, m_beginPtr, bufferLen);
			BUFFER_RELEASE(m_beginPtr);
		}
		m_beginPtr = pNewBuffer;
		m_endPtr = m_beginPtr + bufferLen;
		m_size = newSize;
	}
	return m_size;
}

int32_t AutoBuffer::GetMemSize()
{
	return m_size;
}