//
// Created by adams on 19.10.2025.
//

#include "GradientEdgeDetectorFilter.h"
Bitmap GradientEdgeDetectorFilter::operator()(const Bitmap &b) const {
    auto c = Bitmap(b.Height(), b.Width());
    for (size_t i = 0; i < b.Height(); ++i) {
        for (size_t j = 0; j < b.Width(); ++j) {
            int cnt = 0;
            for (int delta_i = -1; delta_i <= 1; ++delta_i) {
                for (int delta_j = -1; delta_j <= 1; ++delta_j) {
                    if (delta_i != 0 || delta_j != 0) {
                        if (i < b.Height() - delta_i && static_cast<int>(i) + delta_i >= 0 && j < b.Width() - delta_j &&
                            static_cast<int>(j) + delta_j >= 0) {
                            c.Get(i, j) += b.Get(i + delta_i, j + delta_j);
                            ++cnt;
                        }
                    }
                }
            }
            c.Get(i, j) *= 1.0 / cnt;
            auto [x, y, z] = c.Get(i, j);
            auto [x0, y0, z0] = b.Get(i, j);
            const double max_dist = sqrt(3.0);
            c.Get(i, j) = Bitmap::Pixel(std::hypot(x - x0, y - y0, z - z0) / max_dist);
        }
    }
    return c;
}
