#ifndef DRSDK_OPENGL_SHADER_H
#define DRSDK_OPENGL_SHADER_H

#include <string>

#include "DRBasicDef.h"
#include "glad/glad.h"

namespace drsdk
{
	class DROpenGLShader
	{
		DROpenGLShader();
		~DROpenGLShader();

		virtual DRResult init(const char* vertexCode, const char* fragmentCode);

		virtual DRResult use();

		virtual DRResult setBool(const std::string& name, bool value);

		virtual DRResult setInt(const std::string& name, int value);

		virtual DRResult setFloat(const std::string& name, float value);

	private:
		void checkCompileErrors(unsigned int shader, std::string type);

	private:
		unsigned int m_programID = 0;
	};
}

#endif //DRSDK_OPENGL_SHADER_H
