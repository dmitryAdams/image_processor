//
// Created by adams on 16.10.2025.
//

#ifndef CPP_HSE_TASKS_IMAGE_PROCESSOR_FILTERS_MATRIXFILTER_MATRIXFILTER_H_
#define CPP_HSE_TASKS_IMAGE_PROCESSOR_FILTERS_MATRIXFILTER_MATRIXFILTER_H_
#include "AbstractFilter.h"

// is abstract filter too
class MatrixFilter : virtual public AbstractFilter {
public:
    explicit MatrixFilter(const std::vector<std::vector<double>> &matrix);
    ~MatrixFilter() override = default;
    Bitmap operator()(const Bitmap &b) const override;

private:
    std::vector<std::vector<double>> matrix_;
};

#endif  // CPP_HSE_TASKS_IMAGE_PROCESSOR_FILTERS_MATRIXFILTER_MATRIXFILTER_H_
