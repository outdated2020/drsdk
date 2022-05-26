#ifndef DRSDK_BASE_RENDER_H
#define DRSDK_BASE_RENDER_H

#include <string>
#include <memory>
#include "DRBasicDef.h"
#include "DRBaseVideoFrame.h"

namespace drsdk
{
	class IDRBaseVideoRender
	{
	public:
		IDRBaseVideoRender() {};
		virtual ~IDRBaseVideoRender() {};

		virtual DRResult init() = 0;

		virtual DRResult renderTexutre(const std::shared_ptr<IDRVideoFrame>& srcTex, const std::shared_ptr<IDRVideoFrame>& dstTex) { return DRR_OK; };

		/*
		用于上行纹理并转换成RGBA
		*/
		virtual DRResult renderTexture(const std::shared_ptr<IDRVideoFrame>& frame,
			const std::shared_ptr<IDRVideoFrame>& texture,
			const std::shared_ptr<IDRBaseAllocater>& glAllocater) {
			return DRR_OK;
		};
	};
}

#endif //DRSDK_BASE_RENDER_H
