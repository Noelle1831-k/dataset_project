#include "app.hpp"

using namespace std;

Image Image::clone() const {
    Image copy;
    copy.iid = iid;
    copy.w = w;
    copy.h = h;
    copy.pix = pix;
    return copy;
}

int Image::offset(int x, int y) const {
    return (y * w + x) * 3;
}

void Image::pixel(int x, int y, int &r, int &g, int &b) const {
    int pos = offset(x, y);
    r = pix[pos];
    g = pix[pos + 1];
    b = pix[pos + 2];
}

void Image::put(int x, int y, int r, int g, int b) {
    int pos = offset(x, y);
    pix[pos] = r;
    pix[pos + 1] = g;
    pix[pos + 2] = b;
}

int Store::count() const {
    return static_cast<int>(images.size());
}

bool Store::has(const string &iid) const {
    return images.find(iid) != images.end();
}

Image *Store::get(const string &iid) {
    auto found = images.find(iid);
    if (found == images.end()) {
        return nullptr;
    }
    return &found->second;
}

bool Store::add(const Image &image) {
    if (count() >= MAX_IMAGES) {
        return false;
    }
    images[image.iid] = image;
    return true;
}

bool Store::remove(const string &iid) {
    return images.erase(iid) > 0;
}

vector<Image *> Store::allImages() {
    vector<Image *> result;
    for (auto &entry : images) {
        result.push_back(&entry.second);
    }
    return result;
}

vector<string> Store::ids() const {
    vector<string> result;
    for (const auto &entry : images) {
        result.push_back(entry.first);
    }
    return result;
}
