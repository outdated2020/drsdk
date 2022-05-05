#include "DRPngHelper.h"
#include "png.h"
#include <vector>

namespace drsdk
{
	bool DRWritePng(const DRSizei& size, DRPixelFormat fmt, uint8_t* data, const std::string& path)
	{
		int ret = 0;

		png_structp pPng = png_create_write_struct(PNG_LIBPNG_VER_STRING, nullptr, nullptr, nullptr);
		if (!pPng) {
			return false;
		}

		png_infop pInfo = png_create_info_struct(pPng);
		if (!pInfo) {
			return false;
		}

		ret = setjmp(png_jmpbuf(pPng));

		if (ret) {
			return false;
		}

		FILE* fp = fopen(path.c_str(), "wb");
		if (!fp) {
			return false;
		}

		png_init_io(pPng, fp);

		png_set_IHDR(pPng, pInfo,
			size.nWidth, size.nHeight,
			8,
			PNG_COLOR_TYPE_RGB_ALPHA,
			PNG_INTERLACE_NONE,
			PNG_COMPRESSION_TYPE_BASE,
			PNG_FILTER_TYPE_BASE);

		png_set_packing(pPng);

		png_write_info(pPng, pInfo);

		std::vector<png_byte*> rowPointers(size.nHeight);
		for (int i = 0; i < size.nHeight; i++) {
			rowPointers[i] = data + i * size.nWidth * 4;
		}
		png_write_image(pPng, rowPointers.data());

		png_write_end(pPng, pInfo);

		png_destroy_info_struct(pPng, &pInfo);

		return true;
	}
}