//
// Created by adams on 16.10.2025.
//

#ifndef CPP_HSE_TASKS_IMAGE_PROCESSOR_FILTERS_NEGATIVEFILTER_NEGATIVEFILTER_H_
#define CPP_HSE_TASKS_IMAGE_PROCESSOR_FILTERS_NEGATIVEFILTER_NEGATIVEFILTER_H_
#include "AbstractFilter.h"
class NegativeFilter : virtual public AbstractFilter {
public:
    explicit NegativeFilter() = default;
    ~NegativeFilter() override = default;

    Bitmap operator()(const Bitmap &b) const override;
};

#endif  // CPP_HSE_TASKS_IMAGE_PROCESSOR_FILTERS_NEGATIVEFILTER_NEGATIVEFILTER_H_
