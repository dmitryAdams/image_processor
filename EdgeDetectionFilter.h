//
// Created by adams on 16.10.2025.
//

#ifndef CPP_HSE_TASKS_IMAGE_PROCESSOR_FILTERS_EDGEDETECTIONFILTER_EDGEDETECTIONFILTER_H_
#define CPP_HSE_TASKS_IMAGE_PROCESSOR_FILTERS_EDGEDETECTIONFILTER_EDGEDETECTIONFILTER_H_
#include "GrayScaleFilter.h"
#include "MatrixFilter.h"

class EdgeDetectionFilter : virtual public GrayScaleFilter, MatrixFilter {
public:
    explicit EdgeDetectionFilter(double threshold);
    ~EdgeDetectionFilter() override = default;

    Bitmap operator()(const Bitmap &b) const override;

private:
    double threshold_;
};

#endif  // CPP_HSE_TASKS_IMAGE_PROCESSOR_FILTERS_EDGEDETECTIONFILTER_EDGEDETECTIONFILTER_H_
