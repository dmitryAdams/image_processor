//
// Created by adams on 16.10.2025.
//
#include <fstream>
#include "BMPManager.h"

BMPManager::BMPManager() : bitmap_(nullptr) {
}
void BMPManager::Read(const std::string &input) {
    std::ifstream in(input, std::ios::binary);
    if (!in.is_open()) {
        throw bmp_manager_exceptions::FileNotFoundException(input);
    }
    // Read file header
    if (!in.read(reinterpret_cast<char *>(&file_header_.bfType), sizeof(BITMAPFILEHEADER::bfType))) {
        throw bmp_manager_exceptions::ToShortFileException(input, "BITMAPFILEHEADER::bfType");
    }
    if (!in.read(reinterpret_cast<char *>(&file_header_.bfSize), sizeof(BITMAPFILEHEADER::bfSize))) {
        throw bmp_manager_exceptions::ToShortFileException(input, "BITMAPFILEHEADER::bfSize");
    }
    if (!in.read(reinterpret_cast<char *>(&file_header_.bfReserved1), sizeof(BITMAPFILEHEADER::bfReserved1))) {
        throw bmp_manager_exceptions::ToShortFileException(input, "BITMAPFILEHEADER::bfReserved1");
    }
    if (!in.read(reinterpret_cast<char *>(&file_header_.bfReserved2), sizeof(BITMAPFILEHEADER::bfReserved2))) {
        throw bmp_manager_exceptions::ToShortFileException(input, "BbfReserved2ITMAPFILEHEADER::bfReserved2");
    }
    if (!in.read(reinterpret_cast<char *>(&file_header_.bfOffBits), sizeof(BITMAPFILEHEADER::bfOffBits))) {
        throw bmp_manager_exceptions::ToShortFileException(input, "BITMAPFILEHEADER::bfOffBits");
    }
    // Reading info header
    if (!in.read(reinterpret_cast<char *>(&info_header_.biSize), sizeof(BITMAPINFOHEADER::biSize))) {
        throw bmp_manager_exceptions::ToShortFileException(input, "BITMAPINFOHEADER::biSize");
    }
    if (!in.read(reinterpret_cast<char *>(&info_header_.biWidth), sizeof(BITMAPINFOHEADER::biWidth))) {
        throw bmp_manager_exceptions::ToShortFileException(input, "BITMAPINFOHEADER::biWidth");
    }
    if (!in.read(reinterpret_cast<char *>(&info_header_.biHeight), sizeof(BITMAPINFOHEADER::biHeight))) {
        throw bmp_manager_exceptions::ToShortFileException(input, "BITMAPINFOHEADER::biHeight");
    }
    if (!in.read(reinterpret_cast<char *>(&info_header_.biPlanes), sizeof(BITMAPINFOHEADER::biPlanes))) {
        throw bmp_manager_exceptions::ToShortFileException(input, "BITMAPINFOHEADER::biPlanes");
    }
    if (!in.read(reinterpret_cast<char *>(&info_header_.biBitCount), sizeof(BITMAPINFOHEADER::biBitCount))) {
        throw bmp_manager_exceptions::ToShortFileException(input, "BITMAPINFOHEADER::biBitCount");
    }
    if (!in.read(reinterpret_cast<char *>(&info_header_.biCompression), sizeof(BITMAPINFOHEADER::biCompression))) {
        throw bmp_manager_exceptions::ToShortFileException(input, "BITMAPINFOHEADER::biCompression");
    }
    if (!in.read(reinterpret_cast<char *>(&info_header_.biSizeImage), sizeof(BITMAPINFOHEADER::biSizeImage))) {
        throw bmp_manager_exceptions::ToShortFileException(input, "BITMAPINFOHEADER::biSizeImage");
    }
    if (!in.read(reinterpret_cast<char *>(&info_header_.biXPelsPerMeter), sizeof(BITMAPINFOHEADER::biXPelsPerMeter))) {
        throw bmp_manager_exceptions::ToShortFileException(input, "BITMAPINFOHEADER::biXPelsPerMeter");
    }
    if (!in.read(reinterpret_cast<char *>(&info_header_.biYPelsPerMeter), sizeof(BITMAPINFOHEADER::biYPelsPerMeter))) {
        throw bmp_manager_exceptions::ToShortFileException(input, "BITMAPINFOHEADER::biYPelsPerMeter");
    }
    if (!in.read(reinterpret_cast<char *>(&info_header_.biClrUsed), sizeof(BITMAPINFOHEADER::biClrUsed))) {
        throw bmp_manager_exceptions::ToShortFileException(input, "BITMAPINFOHEADER::biClrUsed");
    }
    if (!in.read(reinterpret_cast<char *>(&info_header_.biClrImportant), sizeof(BITMAPINFOHEADER::biClrImportant))) {
        throw bmp_manager_exceptions::ToShortFileException(input, "BITMAPINFOHEADER::biClrImportant");
    }
    // reading image
    size_t padding = (4 - info_header_.biWidth * 3 % 4) % 4;
    std::vector<uint8_t> trash(padding);
    bitmap_ = std::make_unique<Bitmap>(info_header_.biHeight, info_header_.biWidth);
    // there is no any alignment in unsigned char[], for better reading from file
    unsigned char pixel[3];
    for (LONG current_string = 0; current_string < info_header_.biHeight; ++current_string) {
        for (LONG current_column = 0; current_column < info_header_.biWidth; ++current_column) {
            if (!in.read(reinterpret_cast<char *>(pixel), 3)) {
                throw bmp_manager_exceptions::ToShortFileException(input, "BITMAP");
            }
            bitmap_->Get(current_string, current_column) = Bitmap::Pixel(pixel[0], pixel[1], pixel[2]);
        }
        // there is maybe <padding> meaningless bytes in file using for alignment modulo 4
        if (!in.read(reinterpret_cast<char *>(trash.data()), static_cast<std::streamsize>(padding))) {
            throw bmp_manager_exceptions::ToShortFileException(input, "BITMAP");
        }
    }
    in.close();
}
void BMPManager::Write(const std::string &output) {
    if (bitmap_ == nullptr) {
        throw bmp_manager_exceptions::AnyBitmapMissingException();
    }
    std::ofstream out(output, std::ios::binary);
    if (!out.is_open()) {
        throw bmp_manager_exceptions::FileNotFoundException(output);
    }
    // write file header
    if (!out.write(reinterpret_cast<char *>(&file_header_.bfType), sizeof(BITMAPFILEHEADER::bfType))) {
        throw bmp_manager_exceptions::WriteIntoFileException(output, "BITMAPFILEHEADER::bfType");
    }
    if (!out.write(reinterpret_cast<char *>(&file_header_.bfSize), sizeof(BITMAPFILEHEADER::bfSize))) {
        throw bmp_manager_exceptions::WriteIntoFileException(output, "BITMAPFILEHEADER::bfSize");
    }
    if (!out.write(reinterpret_cast<char *>(&file_header_.bfReserved1), sizeof(BITMAPFILEHEADER::bfReserved1))) {
        throw bmp_manager_exceptions::WriteIntoFileException(output, "BITMAPFILEHEADER::bfReserved1");
    }
    if (!out.write(reinterpret_cast<char *>(&file_header_.bfReserved2), sizeof(BITMAPFILEHEADER::bfReserved2))) {
        throw bmp_manager_exceptions::WriteIntoFileException(output, "BbfReserved2ITMAPFILEHEADER::bfReserved2");
    }
    if (!out.write(reinterpret_cast<char *>(&file_header_.bfOffBits), sizeof(BITMAPFILEHEADER::bfOffBits))) {
        throw bmp_manager_exceptions::WriteIntoFileException(output, "BITMAPFILEHEADER::bfOffBits");
    }
    // write info header
    if (!out.write(reinterpret_cast<char *>(&info_header_.biSize), sizeof(BITMAPINFOHEADER::biSize))) {
        throw bmp_manager_exceptions::WriteIntoFileException(output, "BITMAPINFOouHEADER::biSize");
    }
    if (!out.write(reinterpret_cast<char *>(&info_header_.biWidth), sizeof(BITMAPINFOHEADER::biWidth))) {
        throw bmp_manager_exceptions::WriteIntoFileException(output, "BITMAPINFOHEADER::biWidth");
    }
    if (!out.write(reinterpret_cast<char *>(&info_header_.biHeight), sizeof(BITMAPINFOHEADER::biHeight))) {
        throw bmp_manager_exceptions::WriteIntoFileException(output, "BITMAPINFOHEADER::biHeight");
    }
    if (!out.write(reinterpret_cast<char *>(&info_header_.biPlanes), sizeof(BITMAPINFOHEADER::biPlanes))) {
        throw bmp_manager_exceptions::WriteIntoFileException(output, "BITMAPINFOHEADER::biPlanes");
    }
    if (!out.write(reinterpret_cast<char *>(&info_header_.biBitCount), sizeof(BITMAPINFOHEADER::biBitCount))) {
        throw bmp_manager_exceptions::WriteIntoFileException(output, "BITMAPINFOHEADER::biBitCount");
    }
    if (!out.write(reinterpret_cast<char *>(&info_header_.biCompression), sizeof(BITMAPINFOHEADER::biCompression))) {
        throw bmp_manager_exceptions::WriteIntoFileException(output, "BITMAPINFOHEADER::biCompression");
    }
    if (!out.write(reinterpret_cast<char *>(&info_header_.biSizeImage), sizeof(BITMAPINFOHEADER::biSizeImage))) {
        throw bmp_manager_exceptions::WriteIntoFileException(output, "BITMAPINFOHEADER::biSizeImage");
    }
    if (!out.write(reinterpret_cast<char *>(&info_header_.biXPelsPerMeter),
                   sizeof(BITMAPINFOHEADER::biXPelsPerMeter))) {
        throw bmp_manager_exceptions::WriteIntoFileException(output, "BITMAPINFOHEADER::biXPelsPerMeter");
    }
    if (!out.write(reinterpret_cast<char *>(&info_header_.biYPelsPerMeter),
                   sizeof(BITMAPINFOHEADER::biYPelsPerMeter))) {
        throw bmp_manager_exceptions::WriteIntoFileException(output, "BITMAPINFOHEADER::biYPelsPerMeter");
    }
    if (!out.write(reinterpret_cast<char *>(&info_header_.biClrUsed), sizeof(BITMAPINFOHEADER::biClrUsed))) {
        throw bmp_manager_exceptions::WriteIntoFileException(output, "BITMAPINFOHEADER::biClrUsed");
    }
    if (!out.write(reinterpret_cast<char *>(&info_header_.biClrImportant), sizeof(BITMAPINFOHEADER::biClrImportant))) {
        throw bmp_manager_exceptions::WriteIntoFileException(output, "BITMAPINFOHEADER::biClrImportant");
    }
    // write image
    size_t padding = (4 - info_header_.biWidth * 3 % 4) % 4;
    std::vector<uint8_t> trash(padding);
    // there is no any alignment in unsigned char[], for better writing into file
    unsigned char pixel[3];
    const unsigned char uchar_max = std::numeric_limits<unsigned char>::max();
    for (LONG current_string = 0; current_string < info_header_.biHeight; ++current_string) {
        for (LONG current_column = 0; current_column < info_header_.biWidth; ++current_column) {
            pixel[0] = static_cast<unsigned char>(bitmap_->Get(current_string, current_column).blue * uchar_max);
            pixel[1] = static_cast<unsigned char>(bitmap_->Get(current_string, current_column).green * uchar_max);
            pixel[2] = static_cast<unsigned char>(bitmap_->Get(current_string, current_column).red * uchar_max);
            if (!out.write(reinterpret_cast<char *>(pixel), 3)) {
                throw bmp_manager_exceptions::WriteIntoFileException(output, "BITMAP");
            }
        }
        // there is must be <padding> meaningless bytes in file using for alignment modulo 4
        if (!out.write(reinterpret_cast<char *>(trash.data()), static_cast<std::streamsize>(padding))) {
            throw bmp_manager_exceptions::WriteIntoFileException(output, "BITMAP");
        }
    }
    out.close();
}
const Bitmap &BMPManager::Get() {
    return *bitmap_;
}
void BMPManager::Store(Bitmap b) {
    std::swap(*bitmap_, b);
    info_header_.biHeight = static_cast<LONG>(bitmap_->Height());
    info_header_.biWidth = static_cast<LONG>(bitmap_->Width());
    info_header_.biSizeImage = ((info_header_.biWidth * 3 + 3) / 4 * 4 * info_header_.biHeight);
    file_header_.bfSize = info_header_.biSizeImage + sizeof(BITMAPINFOHEADER) + sizeof(BITMAPFILEHEADER);
}
