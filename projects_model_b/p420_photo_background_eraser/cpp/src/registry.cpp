#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::add(Image image) {
    if (images_.count(image.id) != 0) {
        return false;
    }
    string id = image.id;
    order_.push_back(id);
    images_.emplace(id, std::move(image));
    return true;
}

Image *Registry::find(const string &id) {
    auto found = images_.find(id);
    return found == images_.end() ? nullptr : &found->second;
}

vector<Image *> Registry::all() {
    vector<Image *> result;
    result.reserve(order_.size());
    for (const string &id : order_) {
        result.push_back(&images_.at(id));
    }
    return result;
}

size_t Registry::count() const {
    return order_.size();
}
