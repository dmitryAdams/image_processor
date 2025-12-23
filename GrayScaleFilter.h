//
// Created by adams on 16.10.2025.
//

#ifndef CPP_HSE_TASKS_IMAGE_PROCESSOR_FILTERS_GRAYSCALEFILTER_GRAYSCALEFILTER_H_
#define CPP_HSE_TASKS_IMAGE_PROCESSOR_FILTERS_GRAYSCALEFILTER_GRAYSCALEFILTER_H_
#include "AbstractFilter.h"
class GrayScaleFilter : virtual public AbstractFilter {
public:
    explicit GrayScaleFilter() = default;
    ~GrayScaleFilter() override = default;

    Bitmap operator()(const Bitmap &b) const override;
};

#endif  // CPP_HSE_TASKS_IMAGE_PROCESSOR_FILTERS_GRAYSCALEFILTER_GRAYSCALEFILTER_H_
