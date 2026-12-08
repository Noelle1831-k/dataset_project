#include "common.hpp"

using namespace std;
using namespace engine;
using namespace engine::ops;

namespace {
void repaint(Image &image, const Entry &entry) {
    if (entry.kind == "REPLACE") {
        image.bg = entry.bg;
        return;
    }
    uint8_t value = entry.kind == "ERASE" ? 1 : 0;
    for (int row = entry.y; row < entry.y + entry.h; ++row) {
        for (int col = entry.x; col < entry.x + entry.w; ++col) {
            image.mask[static_cast<size_t>(row * image.width + col)] = value;
        }
    }
}

void check_rect(const Image &image, int x, int y, int w, int h) {
    if (!valid_rect(image, x, y, w, h)) {
        throw Failure(Status::BadArg, "OUT_OF_BOUNDS");
    }
}
}

Image &ops::lookup(Registry &registry, const string &id) {
    Image *image = registry.find(id);
    if (image == nullptr) {
        throw Failure(Status::NotFound, "NOT_FOUND");
    }
    return *image;
}

Image &ops::create(Registry &registry, const string &id, int width, int height, int bg) {
    Image image = make_image(id, width, height, bg);
    if (!registry.add(std::move(image))) {
        throw Failure(Status::BadArg, "DUPLICATE_ID");
    }
    return *registry.find(id);
}

RectOutcome ops::erase(Registry &registry, const string &id, int x, int y, int w, int h) {
    Image &image = lookup(registry, id);
    check_rect(image, x, y, w, h);
    int added = 0;
    for (int row = y; row < y + h; ++row) {
        for (int col = x; col < x + w; ++col) {
            size_t index = static_cast<size_t>(row * image.width + col);
            if (image.mask[index] == 0) {
                image.mask[index] = 1;
                ++added;
            }
        }
    }
    journal::record(image, Entry{"ERASE", x, y, w, h, 0});
    return {&image, added};
}

RectOutcome ops::restore(Registry &registry, const string &id, int x, int y, int w, int h) {
    Image &image = lookup(registry, id);
    check_rect(image, x, y, w, h);
    int removed = 0;
    for (int row = y; row < y + h; ++row) {
        for (int col = x; col < x + w; ++col) {
            size_t index = static_cast<size_t>(row * image.width + col);
            if (image.mask[index] == 1) {
                image.mask[index] = 0;
                ++removed;
            }
        }
    }
    journal::record(image, Entry{"RESTORE", x, y, w, h, 0});
    return {&image, removed};
}

Image &ops::replace(Registry &registry, const string &id, int bg) {
    Image &image = lookup(registry, id);
    if (coverage_bp(image) < REPLACE_MIN_BP) {
        throw Failure(Status::BadArg, "LOW_COVERAGE");
    }
    image.bg = bg;
    journal::record(image, Entry{"REPLACE", 0, 0, 0, 0, bg});
    return image;
}

RollbackOutcome ops::rollback(Registry &registry, const string &id, int steps) {
    Image &image = lookup(registry, id);
    int revision = static_cast<int>(image.journal.size());
    if (steps < 1 || steps > revision) {
        throw Failure(Status::BadArg, "ROLLBACK_RANGE");
    }
    pair<int, int> revisions = journal::rewind(image, steps, repaint);
    return {&image, revisions.first, revisions.second};
}
