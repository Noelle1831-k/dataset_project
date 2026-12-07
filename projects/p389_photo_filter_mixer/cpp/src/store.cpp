#include "app.hpp"

Image *Store::find_image(const std::string &iid) {
    for (size_t i = 0; i < images.size(); i += 1) {
        if (images[i].id == iid) {
            return &images[i];
        }
    }
    return NULL;
}

Filter *Store::find_filter(const std::string &fid) {
    for (size_t i = 0; i < filters.size(); i += 1) {
        if (filters[i].id == fid) {
            return &filters[i];
        }
    }
    return NULL;
}

void Store::add_image(const Image &img) {
    images.push_back(img);
}

void Store::add_filter(const Filter &filt) {
    filters.push_back(filt);
}

std::vector<int> make_pixels(int n, int seed) {
    std::vector<int> buf;
    buf.reserve(n * 3);
    long long state = seed & 0x7FFFFFFF;
    int total = n * 3;
    for (int i = 0; i < total; i += 1) {
        state = (state * 1103515245LL + 12345LL) & 0x7FFFFFFFLL;
        buf.push_back((int)((state >> 16) & 0xFF));
    }
    return buf;
}
