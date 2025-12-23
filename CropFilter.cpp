//
// Created by adams on 16.10.2025.
//

#include "CropFilter.h"
CropFilter::CropFilter(size_t height, size_t width) : height_(height), width_(width) {
}
Bitmap CropFilter::operator()(const Bitmap &b) const {
    auto c = b;
    c.Resize(std::min(b.Height(), height_), std::min(b.Width(), width_));
    return c;
}
