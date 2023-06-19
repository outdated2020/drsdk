#ifndef DRSDK_OPENGL_SHADER_FACTORY
#define DRSDK_OPENGL_SHADER_FACTORY

#include <memory>
#include <map>
#include "DRBasicDef.h"
#include "DRDecoderBasicDef.h"
#include "DROpenGLShader.h"

namespace drsdk
{
	struct GLShaderContext {
		DRPixelFormat pixfmt = DRPIXFMT_NONE;
		int nDepthBit = 8;
		DRColorSpace frmColSpace = COLORSPACE_REC_709;
		DRColorRange frmColRange = DRCOL_RANGE_UNSPECIFIED;
		DRColorSpace canvasColSpace = COLORSPACE_REC_709;
	};

	class DROpenGLShaderFactory
	{
	public:
		static DRResult getOpenGLShader(const GLShaderContext& ctx, std::shared_ptr<DROpenGLShader> &shaderRender);

		static DRResult clear();

	private:
		static DRResult createOpenGLShader(const GLShaderContext& ctx, std::shared_ptr<DROpenGLShader>& shaderRender);
	};
}

#endif //DRSDK_OPENGL_SHADER_FACTORY