#include "common.hpp"

namespace engine {

using namespace std;

Filter *Registry::get_filter(const string &filter_id) {
    auto found = filters_.find(filter_id);
    return found == filters_.end() ? nullptr : &found->second;
}

const Filter *Registry::get_filter(const string &filter_id) const {
    auto found = filters_.find(filter_id);
    return found == filters_.end() ? nullptr : &found->second;
}

Image *Registry::get_image(const string &image_id) {
    auto found = images_.find(image_id);
    return found == images_.end() ? nullptr : &found->second;
}

const Image *Registry::get_image(const string &image_id) const {
    auto found = images_.find(image_id);
    return found == images_.end() ? nullptr : &found->second;
}

void Registry::put_filter(const Filter &preset) {
    filters_[preset.filter_id] = preset;
}

void Registry::put_image(const Image &image) {
    images_[image.image_id] = image;
}

bool Registry::drop_filter(const string &filter_id) {
    return filters_.erase(filter_id) > 0;
}

bool Registry::drop_image(const string &image_id) {
    return images_.erase(image_id) > 0;
}

vector<const Filter *> Registry::filter_ptrs() const {
    vector<const Filter *> values;
    values.reserve(filters_.size());
    for (const auto &entry : filters_) {
        values.push_back(&entry.second);
    }
    return values;
}

const unordered_map<string, Filter> &Registry::filters_map() const {
    return filters_;
}

i64 Registry::filter_count() const {
    return static_cast<i64>(filters_.size());
}

i64 Registry::image_count() const {
    return static_cast<i64>(images_.size());
}

i64 Registry::usage(const string &filter_id) const {
    i64 total = 0;
    for (const auto &entry : images_) {
        for (const Layer &layer : entry.second.layers) {
            if (layer.filter_id == filter_id) {
                ++total;
            }
        }
    }
    return total;
}

i64 Registry::total_layers() const {
    i64 total = 0;
    for (const auto &entry : images_) {
        total += static_cast<i64>(entry.second.layers.size());
    }
    return total;
}

map<string, i64> Registry::category_counts() const {
    map<string, i64> counts;
    for (const auto &entry : filters_) {
        counts[entry.second.category] += 1;
    }
    return counts;
}

}  // namespace engine
