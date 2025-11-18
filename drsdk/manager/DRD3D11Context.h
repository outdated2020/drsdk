#ifndef DR_D3D11_CONTEXT_H
#define DR_D3D11_CONTEXT_H

#include <windows.h>
#include <d3d11.h>
#include <wrl/client.h>
#include <d3dcompiler.h>
#include "IDRRenderContext.h"

namespace drsdk {
	using namespace Microsoft::WRL;

	class DRD3D11Context : public IDRRenderContext {
	public:
		DRD3D11Context(void* hWnd);

		virtual ~DRD3D11Context();

		bool init() override;

		bool makeCurrentContext() override;

		void stop() override;

		void setSwapIntervalEXT(bool bOpen = false) override;

		void swapBuffer() override;

		void resize() override;

		void flush() override;

		void finish() override;

		void clearColor() override;

	private:
		bool initDevice();
	
	private:
		ComPtr<ID3D11Device> m_pDevice = nullptr;
		ComPtr<ID3D11DeviceContext> m_pDeviceContext = nullptr;
		ComPtr<IDXGISwapChain> m_pSwapChain = nullptr;
		ComPtr<ID3D11RenderTargetView> m_pRenderTargetView = nullptr;

		D3D_FEATURE_LEVEL m_featureLevel = D3D_FEATURE_LEVEL_11_0;
		D3D_DRIVER_TYPE m_driverType = D3D_DRIVER_TYPE_NULL;
	};
}

#endif //DR_D3D11_CONTEXT_H