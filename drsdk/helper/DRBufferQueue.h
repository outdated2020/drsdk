#ifndef DRSDK_BUFFER_QUEUE
#define DRSDK_BUFFER_QUEUE

#include <memory>
#include <vector>
#include "DRBasicDef.h"
#include "DRAudioHelper.h"

namespace drsdk
{
	template<typename T>
	class DRBufferQueue
	{
	public:
		DRBufferQueue(int64_t maxBufferSize = 1000) {
			m_nBufferSize = maxBufferSize;
			m_buffer = std::shared_ptr<T>(new T[maxBufferSize], std::default_delete<T[]>());

			memset(m_buffer.get(), 0, sizeof(T) * maxBufferSize);
		};

		~DRBufferQueue() {
			m_buffer = nullptr;
		}

		int enqueueBuffer(const T* buffer, int64_t size) {
			int64_t enqueueSize = std::min(size, m_nBufferSize - m_nEnqueueSize);
			if (enqueueSize > 0) {
				memcpy(m_buffer.get() + m_nEnqueueSize, buffer, enqueueSize * sizeof(T));
				m_nEnqueueSize += enqueueSize;
			}

			return enqueueSize;
		};

		int dequeueBuffer(const T* buffer, int64_t size) {
			int64_t dequeueSize = std::min(size, m_nEnqueueSize);
			if (dequeueSize > 0) {
				memcpy(buffer, m_buffer.get(), dequeueSize * sizeof(T));
				memmove(m_buffer.get() + dequeueSize, m_buffer.get(), dequeueSize);
			}
		};

		int getEnqueueSizse() const {
			return m_nEnqueueSize;
		}

		void clearVideoFrames() {
			memset(m_buffer.get(), 0, m_nEnqueueSize);
			m_nEnqueueSize = 0;
		}

	private:
		std::shared_ptr<T> m_buffer = nullptr;
		int64_t m_nBufferSize = 0;
		int64_t m_nEnqueueSize = 0;
	};

	class DRAudioBufferQueue {
	public:
		DRAudioBufferQueue(int64_t maxBufferCapacity, DRAudioSampleFormat format, int channelNum) 
			:m_nChnCapacity(maxBufferCapacity), m_format(format)
		{
			m_nChannelNum = channelNum;
			int allocChnNum = AudioChannelPlanar(format) ? channelNum : 1;
			int planarSize = AudioChannelPlanar(format) ? maxBufferCapacity : maxBufferCapacity * channelNum;
			int frameSize = bytePerSample(format);

			for (int i = 0; i < allocChnNum; i++) {
				auto buffer = static_cast<void*>(new unsigned char[frameSize * planarSize]);
				m_buffers.push_back(buffer);
			}

			reset();
		}

		~DRAudioBufferQueue() {

			for (auto buffer : m_buffers) {
				delete[] buffer;
			}

			m_buffers.clear();
		}

		int enqueueBuffer(const void** data, int64_t sampleNum) {
			if (m_nChnCapacity - m_nEnqueuqSize < sampleNum) {
				return DRR_OUTOF_MEMORY;
			}

			int nBytePerSample = bytePerSample(m_format);	//每个通道采样点的大小
			bool isPlanar = AudioChannelPlanar(m_format);	//是否为平面结构

			if (isPlanar) {

			}
			else {
				auto remainSizeToEnd = m_nChnCapacity - m_nEnqueuePos;
				if (remainSizeToEnd > sampleNum) {
					memcpy(reinterpret_cast<unsigned char*>(m_buffers[0]) + m_nEnqueuePos * nBytePerSample * m_nChannelNum,
						data[0], sampleNum * nBytePerSample * m_nChannelNum);
				}
				else {
					memcpy(reinterpret_cast<unsigned char*>(m_buffers[0]) + m_nEnqueuePos * nBytePerSample * m_nChannelNum,
						data[0], remainSizeToEnd * nBytePerSample * m_nChannelNum);
					memcpy(reinterpret_cast<unsigned char*>(m_buffers[0]),
						static_cast<const unsigned char*>(data[0]) + remainSizeToEnd * nBytePerSample * m_nChannelNum,
						(sampleNum - remainSizeToEnd) * nBytePerSample * m_nChannelNum);
				}
			}

			m_nEnqueuePos = (m_nEnqueuePos + sampleNum) % m_nChnCapacity;

			m_nEnqueuqSize += sampleNum;

			return sampleNum;
		}

		int deququeBuffer(void** data, int64_t sampleNum) {
			if (m_nEnqueuqSize < sampleNum || sampleNum <= 0) {
				return DRR_INVALID_PARAM;
			}

			int singleSampleByte = bytePerSample(m_format);
			bool bPlanar = AudioChannelPlanar(m_format);
			int plannarSampleNum = bPlanar ? sampleNum : sampleNum * m_nChannelNum;
				
			if (bPlanar) {

			}
			else {
				if (m_nDequeuePos + sampleNum < m_nChnCapacity) {
					memcpy(reinterpret_cast<unsigned char*>(data[0]), 
						static_cast<const unsigned char*>(m_buffers[0]) + m_nDequeuePos * singleSampleByte * m_nChannelNum,
						sampleNum * singleSampleByte * m_nChannelNum);
				}
				else {
					memcpy(reinterpret_cast<unsigned char*>(data[0]),
						static_cast<const unsigned char*>(m_buffers[0]) + m_nDequeuePos * singleSampleByte * m_nChannelNum,
						(m_nChnCapacity - m_nDequeuePos) * singleSampleByte * m_nChannelNum);
					memcpy(reinterpret_cast<unsigned char*>(data[0]) + (m_nChnCapacity - m_nDequeuePos) * singleSampleByte * m_nChannelNum,
						static_cast<const unsigned char*>(m_buffers[0]), (sampleNum - m_nChnCapacity + m_nDequeuePos) * singleSampleByte * m_nChannelNum);
				}
			}

			m_nDequeuePos = (m_nDequeuePos + sampleNum) % m_nChnCapacity;

			m_nEnqueuqSize -= sampleNum;

			return sampleNum;
		}

		int getEnqueueSampleNum() const {
			return m_nEnqueuqSize;
		}

		int getAvailabilitySampleNum() {
			return m_nChnCapacity - m_nEnqueuqSize;
		}

		void reset() {
			int perChnSize = (AudioChannelPlanar(m_format) ? m_nChnCapacity : m_nChnCapacity * m_nChannelNum) * bytePerSample(m_format);

			for (auto buffer : m_buffers) {
				memset(buffer, 0, perChnSize);
			}

			m_nEnqueuqSize = 0;
		}

	private:
		std::vector<void*> m_buffers;
		int64_t m_nChnCapacity = 0;
		int64_t m_nEnqueuqSize = 0;
		int64_t m_nDequeuePos = 0;
		int64_t m_nEnqueuePos = 0;
		int m_nChannelNum = 0;
		DRAudioSampleFormat m_format = DRAUDIO_SAMPLE_NONE;
	};
}

#endif //DRSDK_BUFFER_QUEUE