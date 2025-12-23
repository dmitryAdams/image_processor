//
// Created by adams on 19.10.2025.
//

#include "SeamCarvingFilter.h"
#include "iostream"
#include "numeric"
#include "algorithm"
SeamCarvingFilter::SeamCarvingFilter(size_t iteratoins) : iterations_(iteratoins) {
}

template <class T>
bool AssignMin(T &a, const T &b) {
    if (a > b) {
        a = b;
        return true;
    }
    return false;
}

Bitmap SeamCarvingFilter::operator()(const Bitmap &b) const {
    auto c = GradientEdgeDetectorFilter::operator()(b);
    auto d = b;
    std::cout << "WARNING: seam carving filter can be a little bit slow, don't kill process" << std::endl;
    for (size_t cnt = 0; cnt < iterations_ && cnt < c.Width(); ++cnt) {
        std::vector<std::vector<size_t>> p(c.Height(),
                                           std::vector<size_t>(c.Width(), std::numeric_limits<size_t>::max()));
        const double inf = static_cast<double>(std::max(c.Height(), c.Width()));
        std::vector<std::vector<double>> dp(c.Height(), std::vector<double>(c.Width(), inf));
        for (size_t j = 0; j < c.Width(); ++j) {
            dp[0][j] = c.Get(0, j).blue;
        }
        for (int i = 0; i + 1 < static_cast<int>(c.Height()); ++i) {
            for (int delta = -1; delta <= 1; ++delta) {
                for (int j = std::max(0, -delta); j + std::max(0, delta) < static_cast<int>(c.Width()); ++j) {
                    if (AssignMin(dp[i + 1][j + delta], dp[i][j] + c.Get(i + 1, j + delta).blue)) {
                        p[i + 1][j + delta] = j;
                    }
                }
            }
        }
        size_t best_j = 0;
        for (size_t j = 0; j < c.Width(); ++j) {
            if (dp.back()[j] < dp.back()[best_j]) {
                best_j = j;
            }
        }
        size_t i = c.Height() - 1;
        while (best_j != std::numeric_limits<size_t>::max()) {
            c.Erase(i, best_j);
            d.Erase(i, best_j);
            best_j = p[i][best_j];
            --i;
        }
    }
    return d;
}
