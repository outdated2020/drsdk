#ifndef DRSDK_MEDIA_DEF_H
#define DRSDK_MEDIA_DEF_H

namespace drsdk
{
#if WIN32 || _WIN64
#ifdef DRSDK_EXPORT
#define DRSDK_API __declspec(dllexport)
#else
#define DRSDK_API __declspec(dllimport)
#endif
#else	//linux or macos
#define DRSDK_API
#endif

	enum DRResult {
		DRR_WAIT_PIPELINE = 3,
		DRR_NEXT_UNIT = 2,
		DRR_PROCESS_FINISH = 1,
		DRR_OK = 0,
		DRR_FAIL = -1,
		DRR_INVALID_PARAM =	-2,
		DRR_FILES_NO_EXIST = -3,
		DRR_UNIT_EXIST = -4,
		DRR_ALLOC_FAIL = -5,
	};

	template<typename T>
	struct DRRect {
		T centerX;
		T centerY;
		T width;
		T height;
	};

	enum DRDecodeType {
		DRDECODE_VIDEO_TYPE_AUTO,
		DRDECODE_VIDEO_TYPE_FFMPEG,
		DRDECODE_VIDEO_TYPE_DXVA,
		DRDECODE_VIDEO_TYPE_DX11,
		DRDECODE_VIDEO_TYPE_CUDA,

		DRDECODE_AUDIO_TYPE_AUTO = 0x100,
		DRDECODE_AUDIO_TYPE_FFMPEG,
	};

	enum DRRenderType {
		DRRENDER_VIDEO_TYPE_OPENGL,
		DRRENDER_VIDEO_TYPE_D3D9,
		DRRENDER_VIDEO_TYPE_D3D11,

		DRRENDER_AUDIO_TYPE_WSAAPI,
		DRRENDER_AUDIO_TYPE_XAUDIO,
		DRRENDER_AUDIO_TYPE_OPENAL,
	};
}

#endif // !DRSDK_MEDIA_DEF_H
