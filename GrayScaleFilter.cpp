//
// Created by adams on 16.10.2025.
//

#include "GrayScaleFilter.h"
Bitmap GrayScaleFilter::operator()(const Bitmap &b) const {
    auto c = b;
    const double red_weight = 0.299;
    const double green_weight = 0.587;
    const double blue_weight = 0.114;
    for (size_t h = 0; h < b.Height(); ++h) {
        for (size_t w = 0; w < b.Width(); ++w) {
            auto &pixel = c.Get(h, w);
            pixel = Bitmap::Pixel(red_weight * pixel.red + green_weight * pixel.green + blue_weight * pixel.blue);
        }
    }
    return c;
}
