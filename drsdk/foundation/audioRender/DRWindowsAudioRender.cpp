#include "DRWindowsAudioRender.h"

namespace drsdk
{
	DRWindowsAudioRender::DRWindowsAudioRender()
	{
	}

	DRWindowsAudioRender::~DRWindowsAudioRender()
	{
	}

	DRResult DRWindowsAudioRender::init()
	{
		return DRR_OK;
	}

	DRResult DRWindowsAudioRender::renderSample(std::shared_ptr<IDRAudioSample> samples)
	{
		return DRR_OK;
	}

	DRResult DRWindowsAudioRender::resampleAndEnqueue(const std::shared_ptr<IDRAudioSample>& samples)
	{
		return DRResult();
	}
}
