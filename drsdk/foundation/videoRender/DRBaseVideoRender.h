#ifndef DRSDK_BASE_RENDER_H
#define DRSDK_BASE_RENDER_H

#include <string>
#include <memory>
#include "DRBasicDef.h"
#include "DRBaseVideoFrame.h"
#include "DRBaseAllocator.h"

namespace drsdk
{
	class IDRBaseVideoRender
	{
	public:
		IDRBaseVideoRender(std::shared_ptr<IDRBaseAllocater> allocater) : m_allocater(allocater){};
		virtual ~IDRBaseVideoRender() {};

		virtual DRResult init(const char* pVertexShader, const char* pFragmetnShader) = 0;

		virtual DRResult setBackGroupColor(DRColor<uint8_t> rgba) = 0;

		virtual DRResult renderTexutre(const std::shared_ptr<IDRVideoFrame> &frame, std::shared_ptr<IDRVideoFrame> &texture) = 0;

		virtual DRResult renderBackGroupColor()= 0;

		virtual DRResult resize(int nWidth, int nHeight) = 0;

	public:
		DRColor<uint8_t> m_bgColor{ 0,0,0,0 };
		std::shared_ptr<IDRBaseAllocater> m_allocater = nullptr;
	};
}

#endif //DRSDK_BASE_RENDER_H
