#include "app.hpp"

static const size_t MAX_HISTORY = 16;

bool can_push(const Image &img) {
    return img.history.size() < MAX_HISTORY;
}

bool push_snapshot(Image &img) {
    if (!can_push(img)) {
        return false;
    }
    img.history.push_back(img.px);
    return true;
}

bool undo_image(Image &img) {
    if (img.history.empty()) {
        return false;
    }
    img.px = img.history.back();
    img.history.pop_back();
    img.rev += 1;
    return true;
}

size_t history_depth(const Image &img) {
    return img.history.size();
}

std::string history_summary(const Image &img) {
    return "rev=" + std::to_string(img.rev) + " hist=" + std::to_string(history_depth(img));
}
