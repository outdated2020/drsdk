#include "DROpenGLShader.h"
#include <iostream>

namespace drsdk
{
	DROpenGLShader::DROpenGLShader()
	{
	}
	DROpenGLShader::~DROpenGLShader()
	{
		if (m_programID > 0) {
			glDeleteProgram(m_programID);
		}
	}
	DRResult DROpenGLShader::init(const char* vertexCode, const char* fragmentCode)
	{
		unsigned int nVertexId = 0, nFragmentId = 0;

		nVertexId = glCreateShader(GL_VERTEX_SHADER);
		glShaderSource(nVertexId, 1, &vertexCode, nullptr);
		glCompileShader(nVertexId);
		checkCompileErrors(nVertexId, "vertex");

		nFragmentId = glCreateShader(GL_FRAGMENT_SHADER);
		glShaderSource(nFragmentId, 1, &fragmentCode, nullptr);
		glCompileShader(nFragmentId);
		checkCompileErrors(nFragmentId, "fragment");

		m_programID = glCreateProgram();
		glAttachShader(m_programID, nVertexId);
		glAttachShader(m_programID, nFragmentId);
		glLinkProgram(m_programID);
		checkCompileErrors(m_programID, "PROGRAM");

		glDeleteShader(nVertexId);
		glDeleteShader(nFragmentId);

		return DRResult();
	}

	bool DROpenGLShader::isReady()
	{
		return m_programID > 0;
	}

	DRResult DROpenGLShader::use()
	{
		glUseProgram(m_programID);
		return DRR_OK;
	}

	DRResult DROpenGLShader::setBool(const std::string& name, bool value)
	{
		glUniform1i(glGetUniformLocation(m_programID, name.c_str()), (int)value);
		return DRR_OK;
	}

	DRResult DROpenGLShader::setInt(const std::string& name, int value)
	{
		glUniform1i(glGetUniformLocation(m_programID, name.c_str()), value);
		return DRR_OK;
	}

	DRResult DROpenGLShader::setFloat(const std::string& name, float value)
	{
		auto loc = glGetUniformLocation(m_programID, name.c_str());
		glUniform1f(loc, value);
		return DRR_OK;
	}

	int DROpenGLShader::GetAttributeLocation(const std::string& name) {
		return glGetAttribLocation(m_programID, name.c_str());
	}

	DRResult DROpenGLShader::bindAttributeLocation(const std::string& name, int value)
	{
		glBindAttribLocation(m_programID, value, name.c_str());
		return DRResult();
	}

	void DROpenGLShader::checkCompileErrors(unsigned int shader, std::string type)
	{
		int success;
		char infoLog[1024];
		if (type != "PROGRAM")
		{
			glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
			if (!success)
			{
				glGetShaderInfoLog(shader, 1024, NULL, infoLog);
				std::cout << "ERROR::SHADER_COMPILATION_ERROR of type: " << type << "\n" << infoLog << "\n -- --------------------------------------------------- -- " << std::endl;
			}
		}
		else
		{
			glGetProgramiv(shader, GL_LINK_STATUS, &success);
			if (!success)
			{
				glGetProgramInfoLog(shader, 1024, NULL, infoLog);
				std::cout << "ERROR::PROGRAM_LINKING_ERROR of type: " << type << "\n" << infoLog << "\n -- --------------------------------------------------- -- " << std::endl;
			}
		}
	}
}