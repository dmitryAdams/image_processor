//
// Created by adams on 16.10.2025.
//

#include "AbstractFilter.h"
AbstractFilter::~AbstractFilter() {
}
Bitmap AbstractFilter::operator()(const Bitmap &b) const {
    return b;
}
