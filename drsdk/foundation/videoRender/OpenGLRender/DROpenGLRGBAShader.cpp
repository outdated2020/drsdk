#include "DROpenGLShaderCode.h"
namespace drsdk {
	const char* pRgbaVertexShader = R"(
		#version 330 core
		layout (location = 0) in vec4 vertexIn;
		layout (location = 1) in vec2 textureIn;
		out vec2 textureOut;

		void main(void)
		{
			gl_Position = vertexIn;
			textureOut = vec2(1.0 - textureIn.x, 1.0 - textureIn.y);
		}
	)";

	const char* pRgbaFragmentShader = R"(
		in vec2 textureOut;
		uniform sampler2D tex;
		void main(void)
		{
			gl_FragColor = texture2D(tex, textureOut);
		}
	)";
}
