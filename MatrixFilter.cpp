//
// Created by adams on 16.10.2025.
//

#include "MatrixFilter.h"
#include <stdexcept>
#include <cmath>
Bitmap MatrixFilter::operator()(const Bitmap &b) const {
    // Жизненно необходим знаковый тип, т.к. нужны отрицательные числа
    // предполагаем, что матриц с .size() > 2 ^ 63 - 1 нет  XD
    size_t matrix_height = matrix_.size();
    size_t matrix_width = matrix_[0].size();
    Bitmap c(b.Height(), b.Width());

    for (size_t h = 0; h < b.Height(); ++h) {
        for (size_t w = 0; w < b.Width(); ++w) {
            Bitmap::Pixel current_pixel(0, 0, 0);
            for (size_t i = 0; i < matrix_height; ++i) {
                for (size_t j = 0; j < matrix_width; ++j) {
                    size_t cur_i = 0;
                    size_t cur_j = 0;
                    if (h + i < matrix_height / 2) {
                        cur_i = 0;
                    } else if (h + i - matrix_height / 2 >= b.Height()) {
                        cur_i = b.Height() - 1;
                    } else {
                        cur_i = h + i - matrix_height / 2;
                    }
                    if (w + j < matrix_width / 2) {
                        cur_j = 0;
                    } else if (w + j - matrix_width / 2 >= b.Width()) {
                        cur_j = b.Width() - 1;
                    } else {
                        cur_j = w + j - matrix_width / 2;
                    }
                    current_pixel += b.Get(cur_i, cur_j) * matrix_[i][j];
                }
            }
            current_pixel.Normalize();
            c.Get(h, w) = current_pixel;
        }
    }
    return c;
}
MatrixFilter::MatrixFilter(const std::vector<std::vector<double>> &matrix) : matrix_(matrix) {
    if (matrix.size() % 2 == 0) {
        throw std::logic_error("Matrix is asymmetric");
    }
}
