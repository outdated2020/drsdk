#include "DROpenGLShaderCode.h"
#include "DRShaderUtils.h"

namespace drsdk
{
	const std::string pYuv420ToRgbaVertexShader = R"(
		#version 330 core
		layout (location = 0) in vec4 vertexIn;
		layout (location = 1) in vec2 textureIn;
		out vec2 textureOut;

		void main(void)
		{
			gl_Position = vertexIn;
			textureOut = textureIn;
		}
	)";

	const std::string pYuv420ToRgbaFragmentShader = R"(
		in vec2 textureOut;
		uniform sampler2D tex_y;
		uniform sampler2D tex_u;
		uniform sampler2D tex_v;
		void main(void)
		{
			vec3 yuv;
			vec3 rgb;
			yuv.x = texture2D(tex_y, textureOut).r;
			yuv.y = texture2D(tex_u, textureOut).r - 0.5;
			yuv.z = texture2D(tex_v, textureOut).r - 0.5;
			rgb = mat3(1.0, 1.0, 1.0,
				0.0, -0.39465, 2.03211,
				1.13983, -0.58060, 0.0) * yuv;
			gl_FragColor = vec4(rgb, 1.0);
		}
	)";

	const std::string pNV12ToRgbaVertexShader = R"(
		#version 330 core
		layout (location = 0) in vec4 vertexIn;
		layout (location = 1) in vec2 textureIn;

		out vec2 textureOut;

		void main(void)
		{
			gl_Position = vertexIn;
			textureOut = textureIn;
		}
	)";

	const std::string pNV12ToRgbaFragmentShader = R"(
		in vec2 textureOut;
		uniform sampler2D tex_y;
		uniform sampler2D tex_uv;

		void main(void)
		{
			vec3 yuv;
			vec3 rgb;
			yuv.x = texture2D(tex_y, textureOut).r;
			yuv.y = texture2D(tex_uv, textureOut).r - 0.5;
			yuv.z = texture2D(tex_uv, textureOut).a - 0.5;
			rgb = mat3(1.0, 1.0, 1.0,
				0.0, -0.39465, 2.03211,
				1.13983, -0.58060, 0.0) * yuv;
			gl_FragColor = vec4(rgb, 1.0);
		}
	)";
}