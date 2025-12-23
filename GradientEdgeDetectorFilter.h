//
// Created by adams on 19.10.2025.
//

#ifndef CPP_HSE_TASKS_IMAGE_PROCESSOR_FILTERS_GRADIENTEDGEDETECTORFILTER_GRADIENTEDGEDETECTORFILTER_H_
#define CPP_HSE_TASKS_IMAGE_PROCESSOR_FILTERS_GRADIENTEDGEDETECTORFILTER_GRADIENTEDGEDETECTORFILTER_H_
#include "AbstractFilter.h"
class GradientEdgeDetectorFilter : virtual public AbstractFilter {
public:
    explicit GradientEdgeDetectorFilter() = default;
    ~GradientEdgeDetectorFilter() override = default;

    Bitmap operator()(const Bitmap &b) const override;
};

#endif  // CPP_HSE_TASKS_IMAGE_PROCESSOR_FILTERS_GRADIENTEDGEDETECTORFILTER_GRADIENTEDGEDETECTORFILTER_H_
