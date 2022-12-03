#ifndef DRSDK_BASE_RENDER_H
#define DRSDK_BASE_RENDER_H

#include <string>
#include <memory>
#include "DRBasicDef.h"
#include "DRBaseVideoFrame.h"
#include "DRGraphContext.h"

namespace drsdk
{
	class IDRBaseVideoRender
	{
	public:
		IDRBaseVideoRender() {};
		virtual ~IDRBaseVideoRender() {};

		virtual DRResult init() = 0;

		/*
		用于上行纹理并转换成RGBA
		*/
		virtual DRResult renderTexture(const std::shared_ptr<IDRVideoFrame>& frame,
			const std::shared_ptr<IDRVideoFrame>& texture,
			const std::shared_ptr<IDRBaseAllocater>& glAllocater) {
			return DRR_OK;
		};

		virtual DRResult renderTextureEx(const std::shared_ptr<IDRVideoFrame>& frame,
			std::shared_ptr<IDRVideoFrame> texture,
			const std::shared_ptr<DRGraphContext>& context) {
			return DRR_OK;
		}
	};
}

#endif //DRSDK_BASE_RENDER_H
