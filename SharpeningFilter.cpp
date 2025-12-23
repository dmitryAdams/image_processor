//
// Created by adams on 16.10.2025.
//

#include "SharpeningFilter.h"
Bitmap SharpeningFilter::operator()(const Bitmap &b) const {
    // NRVO MAGIC, (99,9%) THERE IS NO COPIES!!!
    return MatrixFilter::operator()(b);
}
// Yeah that's just a magic number, it depends on TS )) Read TS )) I'm just a programmer
// It is such "strange" realisation, because we may want to use Sharpening Filter out of there and won't want to think
// "Hey, it's just a MatrixFilter!"
// And Matrix Filter is abstract class (at leat by meaning), because we DON'T want to apply strange matrices without
// using a wrapper

constexpr double MagicFive = 5.0;
SharpeningFilter::SharpeningFilter()
    : MatrixFilter(std::vector<std::vector<double>>{{0.0, -1.0, 0.0}, {-1.0, MagicFive, -1.0}, {0.0, -1.0, 0.0}}) {
}
