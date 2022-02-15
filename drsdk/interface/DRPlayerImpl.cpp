#include "DRPlayerImpl.h"

using namespace drsdk;

DRPlayerInitParam::DRPlayerInitParam() {
	videoDeocdeType = DRDECODE_VIDEO_TYPE_FFMPEG;
	videoRenderType = DRRENDER_VIDEO_TYPE_OPENGL;
	audioDecodeType = DRDECODE_AUDIO_TYPE_FFMPEG;
	audioRenderType = DRRENDER_AUDIO_TYPE_WSAAPI;
	seekDoneCallBack = nullptr;
}

DRPlayerImpl::DRPlayerImpl()
{
}

DRPlayerImpl::~DRPlayerImpl()
{
}

DRResult DRPlayerImpl::setConfig(const DRPlayerInitParam& param)
{
	std::lock_guard<std::mutex> lk(m_mtx);
	return DRResult();
}

DRResult DRPlayerImpl::play()
{
	std::lock_guard<std::mutex> lk(m_mtx);
	
	return DRResult();
}

DRResult DRPlayerImpl::seek(int64_t timestamp)
{
	std::lock_guard<std::mutex> lk(m_mtx);
	return DRResult();
}

DRResult DRPlayerImpl::pause()
{
	std::lock_guard<std::mutex> lk(m_mtx);
	return DRResult();
}

DRResult DRPlayerImpl::setWindow(const void* HWND)
{
	std::lock_guard<std::mutex> lk(m_mtx);
	return DRResult();
}

DRResult DRPlayerImpl::setPlaySource(const void* pPath, int64_t startTimeStamp, DRRect<float>& displayArea)
{
	std::lock_guard<std::mutex> lk(m_mtx);
	return DRR_OK;
}

DRResult DRPlayerImpl::prepare()
{
	std::lock_guard<std::mutex> lk(m_mtx);
	return DRR_OK;
}

DRResult DRPlayerImpl::stop()
{
	std::lock_guard<std::mutex> lk(m_mtx);
	return DRR_OK;
}

DRResult DRPlayerImpl::setListener(std::shared_ptr<IDRListener> listener)
{
	std::lock_guard<std::mutex> lk(m_mtx);
	return DRR_OK;
}
