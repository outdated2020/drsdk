#include "DROpenGLShaderFactory.h"
#include "DROpenGLShaderCode.h"

//shader index struct
// DRPixelFormat: 8 
// DepthBit:	 4
// DRColorSpace: 4
// DRColorRange: 4
// DRColorSpace: 4
//#define GENERATE_SHADER_CODE(pixfmt, DepthBit, frmCS, frmCR, cvsCS) (((pixfmt)<< 16) & ((DepthBit) << 12) & ((frmCS) << 8) & ((frmCR) << 4) & (cvsCS))

namespace drsdk
{
	static std::map<uint64_t, std::shared_ptr<DROpenGLShader>> g_mapShader;

	constexpr int generateShaderIndex(int pixfmt, int depthBit, int frameColorSpace, int frameColorRange, int canvasColorSpace) {
		return (((pixfmt) << 16) | ((depthBit) << 12) | ((frameColorSpace) << 8) | ((frameColorRange) << 4) | (canvasColorSpace));
	}

	DRResult DROpenGLShaderFactory::getOpenGLShader(const GLShaderContext& ctx, std::shared_ptr<DROpenGLShader>& shaderRender)
	{
		auto shaderCode = generateShaderIndex(ctx.pixfmt, ctx.nDepthBit, ctx.frmColSpace, ctx.frmColRange, ctx.canvasColSpace);
		
		auto iter = g_mapShader.find(shaderCode);
		if (iter == g_mapShader.end()) {
			auto ret = DROpenGLShaderFactory::createOpenGLShader(ctx, shaderRender);
			g_mapShader.insert(std::make_pair(shaderCode, shaderRender));
			return ret;
		}
		else {
			shaderRender = iter->second;
			return DRR_OK;
		}

		return DRR_OK;
	}

	DRResult DROpenGLShaderFactory::clear()
	{
		g_mapShader.clear();

		return DRR_OK;
	}

	DRResult DROpenGLShaderFactory::createOpenGLShader(const GLShaderContext& ctx, std::shared_ptr<DROpenGLShader>& shaderRender)
	{
		auto index = generateShaderIndex(ctx.pixfmt, ctx.nDepthBit, ctx.frmColSpace, ctx.frmColRange, ctx.canvasColSpace);

		std::shared_ptr<DROpenGLShader> shader = std::make_shared<DROpenGLShader>();

		switch (index) {
		case generateShaderIndex(DRPIXFMT_YUV420P, 8, COLORSPACE_REC_709, DRCOL_RANGE_UNSPECIFIED, COLORSPACE_REC_709):
			shader->init(pYuv420ToRgbaVertexShader, pYuv420ToRgbaFragmentShader);
			break;
		case generateShaderIndex(DRPIXFMT_NV12, 8, COLORSPACE_REC_709, DRCOL_RANGE_UNSPECIFIED, COLORSPACE_REC_709):
			shader->init(pNV12ToRgbaVertexShader, pNV12ToRgbaFragmentShader);
			break;
		case generateShaderIndex(DRPIXFMT_YUV422P10LE, 10, COLORSPACE_REC_709, DRCOL_RANGE_UNSPECIFIED, COLORSPACE_REC_709):
			shader->init(pYuv420ToRgbaVertexShader, pYuv422P10LEToRgbaFragmentShader);
			break;
		case generateShaderIndex(DRPIXFMT_RGBA, 8, COLORSPACE_REC_709, DRCOL_RANGE_UNSPECIFIED, COLORSPACE_REC_709):
			shader->init(pRgbaVertexShader, pRgbaFragmentShader);
			break;
		default:
			break;
		}

		shaderRender = shader;

		return DRResult();
	}
}