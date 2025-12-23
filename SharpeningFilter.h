//
// Created by adams on 16.10.2025.
//

#ifndef CPP_HSE_TASKS_IMAGE_PROCESSOR_FILTERS_SHARPENINGFILTER_SHARPENINGFILTER_H_
#define CPP_HSE_TASKS_IMAGE_PROCESSOR_FILTERS_SHARPENINGFILTER_SHARPENINGFILTER_H_
#include "MatrixFilter.h"
class SharpeningFilter : virtual public MatrixFilter {
public:
    explicit SharpeningFilter();
    ~SharpeningFilter() override = default;
    Bitmap operator()(const Bitmap &b) const override;
};

#endif  // CPP_HSE_TASKS_IMAGE_PROCESSOR_FILTERS_SHARPENINGFILTER_SHARPENINGFILTER_H_
