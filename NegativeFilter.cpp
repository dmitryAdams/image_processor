//
// Created by adams on 16.10.2025.
//

#include "NegativeFilter.h"
#include "limits"
Bitmap NegativeFilter::operator()(const Bitmap &b) const {
    auto c = b;
    for (size_t h = 0; h < b.Height(); ++h) {
        for (size_t w = 0; w < b.Width(); ++w) {
            auto &[blue, green, red] = c.Get(h, w);
            blue = 1.0 - blue;
            green = 1.0 - green;
            red = 1.0 - red;
        }
    }
    return c;
}
