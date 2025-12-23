//
// Created by adams on 16.10.2025.
//

#ifndef CPP_HSE_TASKS_IMAGE_PROCESSOR_BMPMANAGER_BMPMANAGER_H_
#define CPP_HSE_TASKS_IMAGE_PROCESSOR_BMPMANAGER_BMPMANAGER_H_
#include <memory>
#include "Bitmap.h"
#include "BMPManagerException.cpp"

class BMPManager {
public:
    BMPManager();
    void Read(const std::string &input);
    void Write(const std::string &output);
    const Bitmap &Get();
    void Store(Bitmap b);

private:
    // There are structures from official microsoft documentation, they named using codestyle from that documentation
    struct BITMAPFILEHEADER {
        WORD bfType;
        DWORD bfSize;
        WORD bfReserved1;
        WORD bfReserved2;
        DWORD bfOffBits;
    } file_header_;
    struct BITMAPINFOHEADER {
        DWORD biSize;
        LONG biWidth;
        LONG biHeight;
        WORD biPlanes;
        WORD biBitCount;
        DWORD biCompression;
        DWORD biSizeImage;
        LONG biXPelsPerMeter;
        LONG biYPelsPerMeter;
        DWORD biClrUsed;
        DWORD biClrImportant;
    } info_header_;
    std::unique_ptr<Bitmap> bitmap_;
};

#endif  // CPP_HSE_TASKS_IMAGE_PROCESSOR_BMPMANAGER_BMPMANAGER_H_
