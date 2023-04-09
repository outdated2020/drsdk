#ifndef DRSDK_PLAYER_IMPL_H
#define DRSDK_PLAYER_IMPL_H

#include <memory>
#include <mutex>
#include "DRPlayer.h"
#include "DRGraph.h"

namespace drsdk
{
	class DRPlayerImpl : public IDRPlayer
	{
	public:
		DRPlayerImpl();
		virtual ~DRPlayerImpl();

		// Í¨¹ý IDRPlayer ¼Ì³Ð
		virtual DRResult setConfig(const DRPlayerInitParam& param) override;

		virtual DRResult play() override;

		virtual DRResult seek(int64_t timestamp) override;

		virtual DRResult pause() override;

		virtual DRResult setWindow(const void* HWND) override;

		virtual DRResult setPlaySource(const char* pPath, DRRect<float>& displayArea) override;

		virtual DRResult prepare() override;

		virtual DRResult stop() override;

		virtual DRResult setListener(std::shared_ptr<IDRListener> listener) override;

		virtual DRResult resizeWindow(int64_t width, int64_t height) override;

		virtual DRResult init() override;

		virtual DRResult getPipelineGraph() override;

		virtual DRResult updatePipelineGraph() override;

		virtual DRPlayerState getState() const override;

	private:
		std::mutex m_mtx;
		std::shared_ptr<DRGraph> m_pGraph;
		void* m_hWnd = nullptr;
		DRPlayerState m_state;
	};
}

#endif //DRSDK_PLAYER_IMPL_H