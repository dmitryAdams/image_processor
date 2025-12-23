//
// Created by adams on 19.10.2025.
//

#ifndef CPP_HSE_TASKS_IMAGE_PROCESSOR_FILTERS_SEAMCARVINGFILTER_SEAMCARVINGFILTER_H_
#define CPP_HSE_TASKS_IMAGE_PROCESSOR_FILTERS_SEAMCARVINGFILTER_SEAMCARVINGFILTER_H_
#include "GradientEdgeDetectorFilter.h"
class SeamCarvingFilter : virtual public GradientEdgeDetectorFilter {
public:
    explicit SeamCarvingFilter(size_t iteratoins);
    ~SeamCarvingFilter() override = default;

    Bitmap operator()(const Bitmap &b) const override;

private:
    size_t iterations_;
};

#endif  // CPP_HSE_TASKS_IMAGE_PROCESSOR_FILTERS_SEAMCARVINGFILTER_SEAMCARVINGFILTER_H_
