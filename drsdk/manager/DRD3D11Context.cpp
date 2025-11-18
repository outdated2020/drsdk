#include "DRD3D11Context.h"
#include "DRLog.h"

namespace drsdk {
	DRD3D11Context::DRD3D11Context(void* hWnd)
		:IDRRenderContext(hWnd)
	{
	}

	DRD3D11Context::~DRD3D11Context()
	{
	}

	bool DRD3D11Context::makeCurrentContext()
	{
		return true;
	}

	bool DRD3D11Context::init()
	{
		

		return true;
	}

	void DRD3D11Context::stop()
	{
		return;
	}

	void DRD3D11Context::setSwapIntervalEXT(bool bOpen /*= false*/)
	{
		return;
	}

	void DRD3D11Context::swapBuffer()
	{
		if (m_pSwapChain) {
			m_pSwapChain->Present(0, 0);
		}
		return;
	}

	void DRD3D11Context::resize()
	{
		return;
	}

	void DRD3D11Context::flush()
	{
		if (m_pDeviceContext) {
			m_pDeviceContext->Flush();
		}
		return;
	}

	void DRD3D11Context::finish()
	{
		return;
	}

	void DRD3D11Context::clearColor()
	{
		return;
	}
	bool DRD3D11Context::initDevice()
	{
		HRESULT hr = S_OK;

		RECT rc;
		GetClientRect(static_cast<HWND>(getHwnd()), &rc);
		UINT width = rc.right - rc.left;
		UINT height = rc.bottom - rc.top;

		UINT createDeviceFlag = 0;
#ifdef _DEBUG
		createDeviceFlag |= D3D11_CREATE_DEVICE_DEBUG;
#endif //_DEBUG

		D3D_DRIVER_TYPE driverTypes[] = {
			D3D_DRIVER_TYPE_HARDWARE,
			D3D_DRIVER_TYPE_WARP,
			D3D_DRIVER_TYPE_REFERENCE,
		};
		UINT numDriverTypes = ARRAYSIZE(driverTypes);

		D3D_FEATURE_LEVEL featureLevels[] =
		{
			D3D_FEATURE_LEVEL_11_0,
			D3D_FEATURE_LEVEL_10_1,
			D3D_FEATURE_LEVEL_10_0,
		};
		UINT numFeatureLevels = ARRAYSIZE(featureLevels);

		DXGI_SWAP_CHAIN_DESC sd;
		ZeroMemory(&sd, sizeof(sd));
		sd.BufferCount = 1;
		sd.BufferDesc.Width = width;
		sd.BufferDesc.Height = height;
		sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		sd.BufferDesc.RefreshRate.Numerator = 60;
		sd.BufferDesc.RefreshRate.Denominator = 1;
		sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
		sd.OutputWindow = static_cast<HWND>(getHwnd());
		sd.SampleDesc.Count = 1;
		sd.SampleDesc.Quality = 0;
		sd.Windowed = TRUE;

		for (UINT driverTypeIndex = 0; driverTypeIndex < numDriverTypes; ++driverTypeIndex) {
			m_driverType = driverTypes[driverTypeIndex];
			hr = D3D11CreateDeviceAndSwapChain(NULL, m_driverType, NULL, createDeviceFlag, featureLevels, numFeatureLevels,
				D3D11_SDK_VERSION, &sd, m_pSwapChain.GetAddressOf(), m_pDevice.GetAddressOf(), &m_featureLevel, m_pDeviceContext.GetAddressOf());
			if (SUCCEEDED(hr)) {
				break;
			}
			else {
				DRLOGW("call D3D11CreateDeviceAndSwapChain failed, driverType = %d, ret = %d", m_driverType, hr);
			}
		}

		if (FAILED(hr)) {
			DRLOGW("call D3D11CreateDeviceAndSwapChain failed");
			return false;
		}

		//create a render target view
		ComPtr<ID3D11Texture2D> pBackBuffer = nullptr;
		hr = m_pSwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), reinterpret_cast<LPVOID*>(pBackBuffer.GetAddressOf()));
		if (FAILED(hr)) {
			DRLOGW("call swapChain->GetBuffer failed, ret = %d", hr);
			return false;
		}

		hr = m_pDevice->CreateRenderTargetView(pBackBuffer.Get(), NULL, m_pRenderTargetView.GetAddressOf());
		pBackBuffer->Release();
		if (FAILED(hr)) {
			DRLOGW("call device->CreateRenderTargetView failed, ret = %d", hr);
			return false;
		}

		return true;
	}
}
