#ifndef DRSDK_DECODER_BASIC_DEF_H
#define DRSDK_DECODER_BASIC_DEF_H

namespace drsdk
{
	struct DRSizei {
		int nWidth;
		int nHeight;
		DRSizei(int w = 0, int h = 0) :nWidth(w), nHeight(h) {};

		DRSizei operator / (int factor) {
			return { this->nWidth / factor, this->nHeight / factor };
		}

		DRSizei operator * (int factor) {
			return { this->nWidth * factor, this->nHeight * factor };
		}

		DRSizei operator + (const DRSizei& offset) {
			return { this->nWidth + offset.nWidth, this->nHeight + offset.nHeight };
		}

		DRSizei operator - (const DRSizei& offset) {
			return { this->nWidth - offset.nWidth, this->nHeight - offset.nHeight };
		}

		int getArea() const {
			return this->nWidth * this->nHeight;
		}
	};

	
	enum DRPixelFormat {
		DRPIXFMT_NONE = 0,
		DRPIXFMT_RED,
		DRPIXFMT_RED16,
		DRPIXFMT_RED_ALPHA,
		DRPIXFMT_RED_ALPHA16,
		DRPIXFMT_YUV420P,
		DRPIXFMT_YUV420P10LE,
		DRPIXFMT_YUV422P,
		DRPIXFMT_YUV422P10LE,
		DRPIXFMT_NV12,
		DRPIXFMT_NV21,
		DRPIXFMT_RGB,
		DRPIXFMT_RGBA,
		DRPIXFMT_BGRA,
	};

	enum DRCodecId {
		DRCODEC_VIDEO_NONE = 0x00,
		DRCODEC_VIDEO_H264,
		DRCODEC_VIDEO_HEVC,
		DRCODEC_VIDEO_MPEG,

		DRCODEC_AUDIO_NONE = 0x100,
		DRCODEC_AUDIO_G711A,
		DRCODEC_AUDIO_G711U,
		DRCODEC_AUDIO_G726,
		DRCODEC_AUDIO_AAC,
	};

	enum DRAudioSampleFormat {
		DRAUDIO_SAMPLE_NONE,
		DRAUDIO_SAMPLE_U8,
		DRAUDIO_SAMPLE_S16,
		DRAUDIO_SAMPLE_S32,
		DRAUDIO_SAMPLE_S64,
		DRAUDIO_SAMPLE_FLT,
		DRAUDIO_SAMPLE_DBL,
		DRAUDIO_SAMPLE_U8P,
		DRAUDIO_SAMPLE_S16P,
		DRAUDIO_SAMPLE_S32P,
		DRAUDIO_SAMPLE_FLTP,
		DRAUDIO_SAMPLE_DBLP,
		DRAUDIO_SAMPLE_S64P
	};

	//enum class DRDecoderType {
	//	DRDECODER_TYPE_FFMPEG_SW,
	//	DRDECODER_TYPE_FFMPEG_DXVA,
	//};

	typedef struct DRRational {
		int num; ///< Numerator
		int den; ///< Denominator
	} DRRational;

	enum DRColorRange {
		DRCOL_RANGE_UNSPECIFIED = 0,
		DRCOL_RANGE_MPEG = 1,
		DRCOL_RANGE_JPEG = 2,
		DRCOL_RANGE_NB = 3,
	};
}

#endif //DRSDK_DECODER_BASIC_DEF_H
