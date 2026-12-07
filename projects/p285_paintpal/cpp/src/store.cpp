#include "app.hpp"

#include <algorithm>

namespace paintpal {
namespace store {

void new_store(Store &state) {
    state.width = 0;
    state.height = 0;
    state.ready = false;
    state.items.clear();
    state.history.clear();
}

void reset_canvas(Store &state, int width, int height) {
    state.width = width;
    state.height = height;
    state.ready = true;
    state.items.clear();
    state.history.clear();
}

Item *find_item(Store &state, const std::string &ident) {
    for (std::size_t i = 0; i < state.items.size(); i += 1) {
        if (state.items[i].id == ident) {
            return &state.items[i];
        }
    }
    return nullptr;
}

bool insert_item(Store &state, const Item &item) {
    if (find_item(state, item.id) != nullptr) {
        return false;
    }
    state.items.push_back(item);
    return true;
}

void replace_item(Store &state, const Item &item) {
    Item *current = find_item(state, item.id);
    if (current != nullptr) {
        *current = item;
    }
}

bool remove_item(Store &state, const std::string &ident) {
    for (std::size_t i = 0; i < state.items.size(); i += 1) {
        if (state.items[i].id == ident) {
            state.items.erase(state.items.begin() + static_cast<long>(i));
            return true;
        }
    }
    return false;
}

std::vector<std::string> sorted_ids(const Store &state) {
    std::vector<std::string> ids;
    for (std::size_t i = 0; i < state.items.size(); i += 1) {
        ids.push_back(state.items[i].id);
    }
    std::sort(ids.begin(), ids.end());
    return ids;
}

std::vector<const Item *> all_items(const Store &state) {
    std::vector<const Item *> result;
    for (std::size_t i = 0; i < state.items.size(); i += 1) {
        result.push_back(&state.items[i]);
    }
    std::sort(result.begin(), result.end(), [](const Item *left, const Item *right) {
        return left->id < right->id;
    });
    return result;
}

long long clipped_area(const Store &state, const Item &item) {
    int left = std::max(0, item.x);
    int top = std::max(0, item.y);
    int right = std::min(state.width, item.x + item.w);
    int bottom = std::min(state.height, item.y + item.h);
    int width = right - left;
    int height = bottom - top;
    if (width <= 0 || height <= 0) {
        return 0;
    }
    return static_cast<long long>(width) * static_cast<long long>(height);
}

long long stroke_weight(const Store &state, const Item &item) {
    return clipped_area(state, item) * static_cast<long long>(item.opacity);
}

}
}
