#include "app.hpp"

Image::Image() {
    width = 0;
    height = 0;
    replace_color = 255;
    bg_tone = 0;
}

Image::Image(const std::string &id, int w, int h, int seed) {
    image_id = id;
    width = w;
    height = h;
    replace_color = 255;
    bg_tone = 0;
    for (int row = 0; row < height; ++row) {
        for (int col = 0; col < width; ++col) {
            int tone = (row * 61 + col * 37 + seed * 13) % 256;
            pixels.push_back(tone);
            mask.push_back(0);
        }
    }
}

Image Image::clone() const {
    Image other = *this;
    return other;
}

int Image::index(int x, int y) const {
    return y * width + x;
}

int Image::subject_count() const {
    int total = 0;
    for (size_t i = 0; i < mask.size(); ++i) {
        if (mask[i] == 0) {
            total += 1;
        }
    }
    return total;
}

int Image::background_count() const {
    return static_cast<int>(mask.size()) - subject_count();
}

int Store::find_index(const std::string &image_id) const {
    for (size_t i = 0; i < images.size(); ++i) {
        if (images[i].image_id == image_id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

Image &Store::lookup(const std::string &image_id) {
    need_id(image_id);
    int pos = find_index(image_id);
    if (pos < 0) {
        throw Err("NOTFOUND", image_id);
    }
    return images[static_cast<size_t>(pos)];
}

Image Store::create(const std::string &image_id, int width, int height, int seed) {
    need_id(image_id);
    if (find_index(image_id) >= 0) {
        throw Err("EXISTS", image_id);
    }
    if (count() >= MAX_IMAGES) {
        throw Err("RANGE");
    }
    in_range(width, 1, MAX_DIM);
    in_range(height, 1, MAX_DIM);
    in_range(seed, 0, 1000);
    images.push_back(Image(image_id, width, height, seed));
    order.push_back(image_id);
    return images.back();
}

void Store::restore(const Image &image) {
    int pos = find_index(image.image_id);
    if (pos < 0) {
        images.push_back(image);
        order.push_back(image.image_id);
        return;
    }
    images[static_cast<size_t>(pos)] = image;
}

void Store::discard(const std::string &image_id) {
    int pos = find_index(image_id);
    if (pos < 0) {
        return;
    }
    images.erase(images.begin() + pos);
    for (size_t i = 0; i < order.size(); ++i) {
        if (order[i] == image_id) {
            order.erase(order.begin() + static_cast<int>(i));
            break;
        }
    }
}

int Store::count() const {
    return static_cast<int>(order.size());
}

int corners_tone(const Image &image) {
    int w = image.width;
    int h = image.height;
    int a = image.pixels[static_cast<size_t>(image.index(0, 0))];
    int b = image.pixels[static_cast<size_t>(image.index(w - 1, 0))];
    int c = image.pixels[static_cast<size_t>(image.index(0, h - 1))];
    int d = image.pixels[static_cast<size_t>(image.index(w - 1, h - 1))];
    return (a + b + c + d) / 4;
}

Box bbox_of(const Image &image) {
    Box box;
    box.found = false;
    box.x1 = image.width;
    box.y1 = image.height;
    box.x2 = -1;
    box.y2 = -1;
    for (int y = 0; y < image.height; ++y) {
        for (int x = 0; x < image.width; ++x) {
            if (image.mask[static_cast<size_t>(image.index(x, y))] != 0) {
                continue;
            }
            if (x < box.x1) {
                box.x1 = x;
            }
            if (y < box.y1) {
                box.y1 = y;
            }
            if (x > box.x2) {
                box.x2 = x;
            }
            if (y > box.y2) {
                box.y2 = y;
            }
        }
    }
    if (box.x2 >= 0) {
        box.found = true;
    }
    return box;
}
