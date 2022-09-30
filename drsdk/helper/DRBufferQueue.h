#ifndef DRSDK_BUFFER_QUEUE
#define DRSDK_BUFFER_QUEUE

#include <memory>

namespace drsdk
{
	template<typename T>
	class DRBufferQueue
	{
	public:
		DRBufferQueue(int64_t maxBufferSize = 1000) {
			m_nBufferSize = maxBufferSize;
			m_buffer = std::shared_ptr<T>(new T[maxBufferSize], std::default_delete<T[]>());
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
				memcpy(buffer, m_buffer.get(), dequeueSize);
				memmove(m_buffer.get() + dequeueSize, m_buffer.get(), dequeueSize);
			}
		};

		int getEnqueueSizse() const {
			return m_nEnqueueSize;
		}

		void clearBuffer() {
			memset(m_buffer.get(), 0, m_nEnqueueSize);
			m_nEnqueueSize = 0;
		}

	private:
		std::shared_ptr<T> m_buffer = nullptr;
		int64_t m_nBufferSize = 0;
		int64_t m_nEnqueueSize = 0;
	};
}

#endif //DRSDK_BUFFER_QUEUE