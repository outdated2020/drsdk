#include "DROpenGLShaderCode.h"
#include "DRShaderUtils.h"

namespace drsdk
{
	const char* pYuv420ToRgbaVertexShader = R"(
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

	const char* pYuv420ToRgbaFragmentShader = R"(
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
				0.0, -0.1873, 1.8556,
				1.5748, -0.4681, 0.0) * yuv;
			
			gl_FragColor = vec4(rgb, 1.0);
		}
	)";

	/*
	rgb = mat3(1.0, 1.0, 1.0,
				0.0, -0.39465, 2.03211,
				1.13983, -0.58060, 0.0) * yuv;
			gl_FragColor = vec4(rgb, 1.0);

	//YUV
	rgb = mat3(1.0, 1.0, 1.0,
				0.0, -0.21482, 2.12798,
				1.28033, -0.38059, 0.0) * yuv;
			gl_FragColor = vec4(rgb, 1.0);
	*/

	const char* pNV12ToRgbaVertexShader = R"(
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

	const char* pNV12ToRgbaFragmentShader = R"(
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
				0.0, -0.1873, 1.8556,
				1.5748, -0.4681, 0.0) * yuv;
			gl_FragColor = vec4(rgb, 1.0);
		}
	)";

	const char* pYuv422P10LEToRgbaFragmentShader = R"(
		in vec2 textureOut;
		uniform sampler2D tex_y;
		uniform sampler2D tex_u;
		uniform sampler2D tex_v;
		void main(void)
		{
			vec3 yuv;
			vec3 rgb;
			yuv.x = texture2D(tex_y, textureOut).r * 64.0;
			yuv.y = texture2D(tex_u, textureOut).r * 64.0 - 0.5;
			yuv.z = texture2D(tex_v, textureOut).r * 64.0 - 0.5;
			rgb = mat3(1.0, 1.0, 1.0,
				0.0, -0.1873, 1.8556,
				1.5748, -0.4681, 0.0) * yuv;
			gl_FragColor = vec4(rgb, 1.0);
		}
	)";
}