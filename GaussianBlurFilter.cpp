//
// Created by adams on 16.10.2025.
//

#include "GaussianBlurFilter.h"
#include "iostream"
GaussianBlurFilter::GaussianBlurFilter(double sigma) : sigma_(sigma), coef_(1 / (sqrt(2 * M_PI) * sigma)) {
    MakeKernel(std::ceil(3 * sigma_));
}

template <class T>
T Sqr(T x) {
    return x * x;
}
Bitmap GaussianBlurFilter::operator()(const Bitmap &b) const {
    std::vector<double> kernel;
    auto ans = HorizontalBlur(b);
    ans = VerticalBlur(ans);
    return ans;
}
void GaussianBlurFilter::MakeKernel(size_t sz) {
    kernel_.resize(sz + 1);
    kernel_[0] = 1.0;
    for (size_t i = 1; i < kernel_.size(); ++i) {
        kernel_[i] = std::pow(M_E, -static_cast<double>(Sqr(i)) / (2 * Sqr(sigma_)));
    }
}
Bitmap GaussianBlurFilter::HorizontalBlur(const Bitmap &b) const {
    auto ans = Bitmap(b.Height(), b.Width());
    for (size_t i0 = 0; i0 < b.Height(); ++i0) {
        for (size_t j0 = 0; j0 < b.Width(); ++j0) {
            ans.Get(i0, j0) += b.Get(i0, j0) * coef_ * kernel_[0];
            for (size_t delta = 1; delta < kernel_.size(); ++delta) {
                if (j0 < delta) {
                    ans.Get(i0, j0) += b.Get(i0, 0) * coef_ * kernel_[delta];
                } else {
                    ans.Get(i0, j0) += b.Get(i0, j0 - delta) * coef_ * kernel_[delta];
                }
                if (j0 + delta >= b.Width()) {
                    ans.Get(i0, j0) += b.Get(i0, b.Width() - 1) * coef_ * kernel_[delta];
                } else {
                    ans.Get(i0, j0) += b.Get(i0, j0 + delta) * coef_ * kernel_[delta];
                }
            }
        }
    }
    return ans;
}
Bitmap GaussianBlurFilter::VerticalBlur(const Bitmap &b) const {
    auto ans = Bitmap(b.Height(), b.Width());
    for (size_t i0 = 0; i0 < b.Height(); ++i0) {
        for (size_t j0 = 0; j0 < b.Width(); ++j0) {
            ans.Get(i0, j0) += b.Get(i0, j0) * coef_ * kernel_[0];
            for (size_t delta = 1; delta < kernel_.size(); ++delta) {
                if (i0 < delta) {
                    ans.Get(i0, j0) += b.Get(0, j0) * coef_ * kernel_[delta];
                } else {
                    ans.Get(i0, j0) += b.Get(i0 - delta, j0) * coef_ * kernel_[delta];
                }
                if (i0 + delta >= b.Height()) {
                    ans.Get(i0, j0) += b.Get(b.Height() - 1, j0) * coef_ * kernel_[delta];
                } else {
                    ans.Get(i0, j0) += b.Get(i0 + delta, j0) * coef_ * kernel_[delta];
                }
            }
        }
    }
    return ans;
}
