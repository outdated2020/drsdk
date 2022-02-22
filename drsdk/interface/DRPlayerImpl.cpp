#include "DRPlayerImpl.h"

using namespace drsdk;

template<typename T>
DRPlayerInitParam<T>::DRPlayerInitParam() {
	videoDeocdeType = DRDECODE_VIDEO_TYPE_FFMPEG;
	videoRenderType = DRRENDER_VIDEO_TYPE_OPENGL;
	audioDecodeType = DRDECODE_AUDIO_TYPE_FFMPEG;
	audioRenderType = DRRENDER_AUDIO_TYPE_WSAAPI;
	backGroudColor = DRColor<T>{ 0, 0, 0, 0 };
	colorSpace = COLORSPACE_REC_709;
}

DRPlayerImpl::DRPlayerImpl()
{
	m_pGraph = std::make_shared<DRGraph>();
}

DRPlayerImpl::~DRPlayerImpl()
{
}

DRResult DRPlayerImpl::setConfig(const DRPlayerInitParam<uint8_t>& param)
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

DRResult DRPlayerImpl::setWindow(const void* hWnd)
{
	std::lock_guard<std::mutex> lk(m_mtx);
	m_hWnd = (void*)(hWnd);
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

DRResult DRPlayerImpl::resizeWindow(int64_t width, int64_t height)
{
	throw std::logic_error("The method or operation is not implemented.");
}

DRResult DRPlayerImpl::init()
{
	std::lock_guard<std::mutex> lk(m_mtx);

	DRUnitConfig config;
	config.hWnd = m_hWnd;
	m_pGraph->createUnits(config);
	m_pGraph->ready();

	return DRR_OK;
}

DRResult DRPlayerImpl::getPipelineGraph()
{
	return DRR_OK;
}

DRResult DRPlayerImpl::updatePipelineGraph()
{
	return DRR_OK;
}

DRPlayerState DRPlayerImpl::getState() const
{
	return m_state;
}
