#include "DRAudioStreamReader.h"
#include "DRFFmpegDemuxer.h"
#include "DRFFMpegAudioDecoder.h"
#include "DRUtils.h"
#include <chrono>

namespace drsdk {
	DRAudioStreamReader::DRAudioStreamReader()
	{
	}
	DRAudioStreamReader::~DRAudioStreamReader()
	{
	}
	DRResult DRAudioStreamReader::open(const std::string& url)
	{
		if (m_pDemuxer && m_pDemuxer->getUrl() == url) {
			return DRR_OK;
		}

		m_pDemuxer = nullptr;
		m_pDemuxer = std::make_shared<DRFFmpegDemuxer>();

		return m_pDemuxer->open(url);
	}
	DRResult DRAudioStreamReader::getNextSample(std::shared_ptr<IDRAudioSample>& sample)
	{
		RETURN_IF_NULL(m_pDemuxer, DRR_INVALID_STATE);

		sample = decodeOnSample();

		return DRResult();
	}
	DRResult DRAudioStreamReader::getSeekSample(int64_t timestamp, std::shared_ptr<IDRAudioSample>& sample)
	{
		return DRResult();
	}
	std::shared_ptr<IDRAudioSample> DRAudioStreamReader::decodeOnSample()
	{
		std::shared_ptr<IDRAudioSample> sample;

		getOrCreateDecoder();

		while (true) {
			std::shared_ptr<IDRBasePacket> pkt = nullptr;
			auto ret = m_pDemuxer->getNextPacket(DRPacketType::DRPACKET_AUDIO, pkt);
			if (ret != DRR_OK) {
				break;
			}

			ret = m_pDecoder->decode(pkt, sample);
			if (ret == DRR_NEED_MORE_DATA) {
				std::this_thread::sleep_for(std::chrono::milliseconds(2));
				continue;
			}
			else if (ret == DRR_OK) {
				break;
			}
			else if (ret == DRR_INVALID_STATE) {
				return nullptr;
			}
		}

		return sample;
	}

	bool DRAudioStreamReader::getOrCreateDecoder()
	{
		if (m_pDecoder) {
			return DRR_OK;
		}

		m_pDecoder = std::make_shared<DRFFMpegAudioDecoder>("audio_decoder");
		m_pDecoder->init(m_pDemuxer->getDecodeParam(DRMEDIA_AUDIO), DRDECODE_AUDIO_TYPE_FFMPEG);

		return DRR_OK;
	}
}