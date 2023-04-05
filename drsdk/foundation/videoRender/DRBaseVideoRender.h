#ifndef DRSDK_BASE_RENDER_H
#define DRSDK_BASE_RENDER_H

#include <string>
#include <memory>
#include "DRBasicDef.h"
#include "DRBaseVideoFrame.h"
#include "DRGraphContext.h"

namespace drsdk
{
	struct DRVertexInfo {
		float vertexCoord[3] = { 0 };
		float textureCoord[2] = { 0 };
		DRVertexInfo(float vx = 0.0f, float vy = 0.0f, float vz = 0.0f, float tx = 0.0f, float ty = 0.0f) {
			vertexCoord[0] = vx;
			vertexCoord[1] = vy;
			vertexCoord[2] = vz;
			textureCoord[0] = tx;
			textureCoord[1] = ty;
		}
	};

	struct DRVertexData {
		DRVertexInfo tr;
		DRVertexInfo br;
		DRVertexInfo tl;
		DRVertexInfo bl;

		DRVertexData()
			:tr(1.0f, 1.0f, 0.0f, 1.0f, 1.0f)
			,br(1.0f, -1.0f, 0.0f, 1.0f, 0.0f)
			,bl(-1.0f, -1.0f, 0.0f, 0.0f, 0.0f)
			,tl(-1.0f, 1.0f, 0.0f, 0.0f, 1.0f){}

		void setCropData(float top, float left, float bottom, float right) {
			//rt.textureCoord[0] = lt.textureCoord[0] = top;
			//rb.textureCoord[0] = lb.textureCoord[0] = bottom;
			//rt.textureCoord[1] = rb.textureCoord[1] = right;
			//lb.textureCoord[1] = lt.textureCoord[1] = left;

			tr.textureCoord[1] = tl.textureCoord[1] = top;
			bl.textureCoord[0] = tl.textureCoord[0] = left;
			br.textureCoord[1] = bl.textureCoord[1] = bottom;
			tr.textureCoord[0] = br.textureCoord[0] = right;
		}
	};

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
