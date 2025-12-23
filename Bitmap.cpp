//
// Created by adams on 10.10.2025.
//

#include "Bitmap.h"
Bitmap::Bitmap(const Bitmap &other) : bitmap_(other.bitmap_) {
}
Bitmap::Bitmap(Bitmap &&b) {
    bitmap_.swap(b.bitmap_);
}
Bitmap &Bitmap::operator=(Bitmap b) {
    Swap(b);
    return *this;
}
void Bitmap::Swap(Bitmap &other) {
    bitmap_.swap(other.bitmap_);
}
Bitmap::Bitmap(size_t height, size_t width) {
    bitmap_.assign(height, std::vector<Pixel>(width));
}
size_t Bitmap::Width() const {
    return bitmap_[0].size();
}
size_t Bitmap::Height() const {
    return bitmap_.size();
}
Bitmap::Pixel &Bitmap::Get(size_t h, size_t w) {
    return bitmap_[h][w];
}
void Bitmap::Resize(size_t h, size_t w) {
    bitmap_.erase(bitmap_.begin(), bitmap_.end() - static_cast<std::ptrdiff_t>(h));
    bitmap_.shrink_to_fit();
    for (auto &i : bitmap_) {
        i.resize(w);
        i.shrink_to_fit();
    }
}
Bitmap::Pixel::Pixel(unsigned char b, unsigned char g, unsigned char r) : blue(b), green(g), red(r) {
    blue /= std::numeric_limits<unsigned char>::max();
    green /= std::numeric_limits<unsigned char>::max();
    red /= std::numeric_limits<unsigned char>::max();
}

Bitmap::Pixel &operator*=(Bitmap::Pixel &p, double k) {
    p.blue *= k;
    p.green *= k;
    p.red *= k;
    return p;
}
Bitmap::Pixel &operator+=(Bitmap::Pixel &p, const Bitmap::Pixel &other) {
    p.blue += other.blue;
    p.green += other.green;
    p.red += other.red;
    return p;
}
Bitmap::Pixel operator*(Bitmap::Pixel p, double k) {
    p *= k;
    return p;
}
Bitmap::Pixel operator+(Bitmap::Pixel p, const Bitmap::Pixel &other) {
    p += other;
    return p;
}
void Bitmap::Pixel::Normalize() {
    blue = std::min(1.0, std::max(0.0, blue));
    green = std::min(1.0, std::max(0.0, green));
    red = std::min(1.0, std::max(0.0, red));
}
Bitmap::Pixel::Pixel(double mono) : blue(mono), green(mono), red(mono) {
}

Bitmap::Pixel Bitmap::Get(size_t h, size_t w) const {
    return bitmap_[h][w];
}
void Bitmap::Erase(size_t h, size_t w) {
    bitmap_[h].erase(bitmap_[h].begin() + static_cast<std::ptrdiff_t>(w));
}
