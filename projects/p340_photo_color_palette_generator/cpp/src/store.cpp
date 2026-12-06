#include "app.hpp"

Image *findImage(Store &state, const std::string &ident) {
    for (size_t i = 0; i < state.images.size(); i += 1) {
        if (state.images[i]->ident == ident) {
            return state.images[i];
        }
    }
    return NULL;
}

bool hasImage(Store &state, const std::string &ident) {
    return findImage(state, ident) != NULL;
}

Image *createImage(Store &state, const std::string &ident, int width, int height) {
    Image *image = new Image();
    image->ident = ident;
    image->width = width;
    image->height = height;
    image->cells.assign(static_cast<size_t>(width) * static_cast<size_t>(height), UNSET);
    state.images.push_back(image);
    return image;
}

void dropImage(Store &state, const std::string &ident) {
    for (size_t i = 0; i < state.images.size(); i += 1) {
        if (state.images[i]->ident == ident) {
            delete state.images[i];
            state.images.erase(state.images.begin() + static_cast<long>(i));
            return;
        }
    }
}

int cellIndex(const Image &image, int x, int y) {
    return y * image.width + x;
}

bool inBounds(const Image &image, int x, int y) {
    if (x < 0 || x >= image.width) {
        return false;
    }
    if (y < 0 || y >= image.height) {
        return false;
    }
    return true;
}

int filledCount(const Image &image) {
    int total = 0;
    for (size_t i = 0; i < image.cells.size(); i += 1) {
        if (image.cells[i] != UNSET) {
            total += 1;
        }
    }
    return total;
}

std::vector<int> rectCells(const Image &image, int x0, int y0, int x1, int y1) {
    std::vector<int> indices;
    for (int y = y0; y <= y1; y += 1) {
        int base = y * image.width;
        for (int x = x0; x <= x1; x += 1) {
            indices.push_back(base + x);
        }
    }
    return indices;
}

bool validRect(const Image &image, int x0, int y0, int x1, int y1) {
    if (!inBounds(image, x0, y0)) {
        return false;
    }
    if (!inBounds(image, x1, y1)) {
        return false;
    }
    if (x0 > x1 || y0 > y1) {
        return false;
    }
    return true;
}
