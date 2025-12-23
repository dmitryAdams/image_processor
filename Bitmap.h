//
// Created by adams on 10.10.2025.
//

#ifndef CPP_HSE_TASKS_IMAGE_PROCESSOR_BITMAP_BITMAP_H_
#define CPP_HSE_TASKS_IMAGE_PROCESSOR_BITMAP_BITMAP_H_
#include <cstdint>
#include <vector>
#include <string>
#include <cmath>
using WORD = uint16_t;
using DWORD = uint32_t;
using LONG = int32_t;
using BYTE = unsigned char;
class Bitmap {
public:
    friend class BMPManager;
    friend class CropFilter;
    friend class GrayScaleFilter;
    friend class NegativeFilter;
    friend class SharpeningFilter;
    friend class GaussianBlurFilter;
    friend class MatrixFilter;
    friend class EdgeDetectionFilter;
    friend class GradientEdgeDetectorFilter;
    friend class SeamCarvingFilter;
    Bitmap(size_t height, size_t width);
    Bitmap(const Bitmap &);
    Bitmap(Bitmap &&);
    Bitmap &operator=(Bitmap b);
    void Swap(Bitmap &other);
    ~Bitmap() = default;
    size_t Width() const;
    size_t Height() const;
    struct Pixel {
        Pixel() = default;
        explicit Pixel(double mono);
        Pixel(unsigned char b, unsigned char g, unsigned char r);
        double blue;
        double green;
        double red;
        friend Pixel &operator*=(Pixel &p, double k);
        friend Pixel &operator+=(Pixel &p, const Pixel &other);
        friend Pixel operator*(Pixel p, double k);
        friend Pixel operator+(Pixel p, const Pixel &other);
        void Normalize();
    };

protected:
    Pixel &Get(size_t h, size_t w);
    Pixel Get(size_t h, size_t w) const;
    void Resize(size_t h, size_t w);
    void Erase(size_t h, size_t w);

private:
    std::vector<std::vector<Pixel>> bitmap_;
};

#endif  // CPP_HSE_TASKS_IMAGE_PROCESSOR_BITMAP_BITMAP_H_
