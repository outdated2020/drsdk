#ifndef DRSDK_BASE_RENDER_H
#define DRSDK_BASE_RENDER_H

#include <string>
#include <memory>
#include "DRBasicDef.h"
#include "DRBaseVideoFrame.h"

namespace drsdk
{
	class IDRBaseRender
	{
	public:
		IDRBaseRender() {};
		virtual ~IDRBaseRender() = 0;

		virtual DRResult init() = 0;

		virtual DRResult setBackGroupColor(DRColor<uint8_t> rgba) = 0;

		virtual DRResult loadProgram(const std::string &vertexShader, const std::string &fragmentShader) = 0;

		virtual DRResult renderTexutre(std::shared_ptr<IDRVideoFrame> frame) = 0;

		virtual DRResult renderBackGroupColor()= 0;

		virtual DRResult resize(int nWidth, int nHeight) = 0;

	public:
		DRColor<uint8_t> m_bgColor{ 0,0,0,0 };
	};
}

#endif //DRSDK_BASE_RENDER_H
