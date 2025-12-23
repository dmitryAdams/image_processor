//
// Created by adams on 16.10.2025.
//

#ifndef CPP_HSE_TASKS_IMAGE_PROCESSOR_FILTERS_ABSTRACTFILTER_H_
#define CPP_HSE_TASKS_IMAGE_PROCESSOR_FILTERS_ABSTRACTFILTER_H_
#include "Bitmap.h"
class AbstractFilter {
public:
    virtual ~AbstractFilter() = 0;
    virtual Bitmap operator()(const Bitmap &b) const = 0;
};

#endif  // CPP_HSE_TASKS_IMAGE_PROCESSOR_FILTERS_ABSTRACTFILTER_H_
