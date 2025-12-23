//
// Created by adams on 16.10.2025.
//

#ifndef CPP_HSE_TASKS_IMAGE_PROCESSOR_FILTERS_GAUSSIANBLURFILTER_GAUSSIANBLURFILTER_H_
#define CPP_HSE_TASKS_IMAGE_PROCESSOR_FILTERS_GAUSSIANBLURFILTER_GAUSSIANBLURFILTER_H_
#include "AbstractFilter.h"

class GaussianBlurFilter : virtual public AbstractFilter {
public:
    explicit GaussianBlurFilter(double sigma);
    ~GaussianBlurFilter() override = default;

    Bitmap operator()(const Bitmap &b) const override;

private:
    double sigma_;
    double coef_;
    std::vector<double> kernel_;
    void MakeKernel(size_t sz);
    Bitmap HorizontalBlur(const Bitmap &b) const;
    Bitmap VerticalBlur(const Bitmap &b) const;
};

#endif  // CPP_HSE_TASKS_IMAGE_PROCESSOR_FILTERS_GAUSSIANBLURFILTER_GAUSSIANBLURFILTER_H_
