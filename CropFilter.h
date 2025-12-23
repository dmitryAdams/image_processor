//
// Created by adams on 16.10.2025.
//

#ifndef CPP_HSE_TASKS_IMAGE_PROCESSOR_FILTERS_CROPFILTER_CROPFILTER_H_
#define CPP_HSE_TASKS_IMAGE_PROCESSOR_FILTERS_CROPFILTER_CROPFILTER_H_
#include "AbstractFilter.h"
class CropFilter : virtual public AbstractFilter {
public:
    CropFilter(size_t height, size_t width);
    ~CropFilter() override = default;

    Bitmap operator()(const Bitmap &b) const override;

private:
    size_t height_;
    size_t width_;
};

#endif  // CPP_HSE_TASKS_IMAGE_PROCESSOR_FILTERS_CROPFILTER_CROPFILTER_H_
