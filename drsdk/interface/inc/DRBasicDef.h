#ifndef DRSDK_MEDIA_DEF_H
#define DRSDK_MEDIA_DEF_H

namespace drsdk
{
#ifdef WIN32
#ifdef DRSDK_EXPORT
#define DRSDK_API __declspec(dllexport)
#else
#define DRSDK_API __declspec(dllimport)
#endif
#else	//linux or macos
#ifdef DRSDK_EXPORT
#define DRSDK_API __attribute__ ((visibility("default"))) 
#endif
#endif

	enum DRResult {
		DRR_NEED_MORE_DATA = 4,
		DRR_WAIT_PIPELINE = 3,
		DRR_NEXT_UNIT = 2,
		DRR_PROCESS_FINISH = 1,
		DRR_OK = 0,
		DRR_FAIL = -1,
		DRR_INVALID_PARAM = -2,
		DRR_FILES_NO_EXIST = -3,
		DRR_UNIT_EXIST = -4,
		DRR_ALLOC_FAIL = -5,
		DRR_STREAM_REPEAT = -6,
		DRR_PACKET_NO_EXIST = -7,
		DRR_NULLPTR = -8,
		DRR_NOT_INIT = -9,
		DRR_READ_PACKET_ERROR = -10,
		DRR_STREAM_EOF = -11,
		DRR_INVALID_DEMUXER = -12,
		DRR_INVALID_CODER = -13,
		DRR_INVALID_PIPELINE = -14,
		DRR_CODEC_ERROR = -15,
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

		DRRENDER_AUDIO_TYPE_WSAAPI = 0x100,
		DRRENDER_AUDIO_TYPE_XAUDIO,
		DRRENDER_AUDIO_TYPE_OPENAL,
	};

	template<typename T>
	struct DRColor {
		T R;
		T G;
		T B;
		T A;
		DRColor(T r, T g, T b, T a) :R(r), G(g), B(b), A(a) {};
	};

	enum DRColorSpace {
		COLORSPACE_REC_709,
		COLORSPACE_REC_2020,
		COLORSPACE_SRGB,
		COLORSPACE_DCI_P3,
	};
}

#endif // !DRSDK_MEDIA_DEF_H
