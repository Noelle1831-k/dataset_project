#include "app.hpp"

using namespace std;

int clamp(long long value) {
    if (value < 0) {
        return 0;
    }
    if (value > 255) {
        return 255;
    }
    return static_cast<int>(value);
}

long long divTrunc(long long numerator, long long denominator) {
    if (numerator >= 0) {
        return numerator / denominator;
    }
    return -((-numerator) / denominator);
}

int luma(int r, int g, int b) {
    return static_cast<int>((299LL * r + 587LL * g + 114LL * b) / 1000);
}

Stats imageStats(const Image &image) {
    Stats stats;
    stats.n = static_cast<long long>(image.w) * image.h;
    stats.sumR = 0;
    stats.sumG = 0;
    stats.sumB = 0;
    int sumL = 0;
    stats.minL = 255;
    stats.maxL = 0;
    stats.check = 0;
    vector<int> values;
    values.reserve(static_cast<size_t>(stats.n));
    for (size_t pos = 0; pos < image.pix.size(); pos += 3) {
        int r = image.pix[pos];
        int g = image.pix[pos + 1];
        int b = image.pix[pos + 2];
        int value = luma(r, g, b);
        stats.sumR += r;
        stats.sumG += g;
        stats.sumB += b;
        sumL += value;
        stats.check += static_cast<long long>(r) + static_cast<long long>(g) * 256 +
                       static_cast<long long>(b) * 65536;
        values.push_back(value);
        if (value < stats.minL) {
            stats.minL = value;
        }
        if (value > stats.maxL) {
            stats.maxL = value;
        }
    }
    sort(values.begin(), values.end());
    if (stats.n % 2 == 1) {
        stats.medL = values[static_cast<size_t>(stats.n / 2)];
    } else {
        size_t high = static_cast<size_t>(stats.n / 2);
        stats.medL = (values[high - 1] + values[high]) / 2;
    }
    stats.avgR = static_cast<int>(stats.sumR / stats.n);
    stats.avgG = static_cast<int>(stats.sumG / stats.n);
    stats.avgB = static_cast<int>(stats.sumB / stats.n);
    stats.avgL = sumL / static_cast<int>(stats.n);
    return stats;
}

vector<int> histogram(const Image &image) {
    vector<int> bins(8, 0);
    for (size_t pos = 0; pos < image.pix.size(); pos += 3) {
        int value = luma(image.pix[pos], image.pix[pos + 1], image.pix[pos + 2]);
        bins[static_cast<size_t>(value / 32)] += 1;
    }
    return bins;
}
