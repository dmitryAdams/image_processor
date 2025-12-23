//
// Created by adams on 16.10.2025.
//
#include <limits>
#include "EdgeDetectionFilter.h"

// It's a good constant, which are required by edge detection filter ts
constexpr double MagicFour = 4.0;

EdgeDetectionFilter::EdgeDetectionFilter(double threshold)
    : GrayScaleFilter(),
      MatrixFilter(std::vector<std::vector<double>>{{0.0, -1.0, 0.0}, {-1.0, MagicFour, -1.0}, {0.0, -1.0, 0.0}}),
      threshold_(threshold) {
}
Bitmap EdgeDetectionFilter::operator()(const Bitmap &b) const {
    auto c = GrayScaleFilter::operator()(b);
    c = MatrixFilter::operator()(c);
    for (size_t h = 0; h < c.Height(); ++h) {
        for (size_t w = 0; w < c.Width(); ++w) {
            auto &[blue, green, red] = c.Get(h, w);
            // There was GrayScaleFilter before, so blue == red == green (pseudo code)
            // so it make sence to compare only one color
            if (blue > threshold_) {
                blue = green = red = 1.0f;
            } else {
                blue = green = red = 0.0f;
            }
        }
    }
    return c;
}
