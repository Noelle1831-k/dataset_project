#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

Layout *Registry::create(const string &ident, int width, int height) {
    if (layouts_.find(ident) != layouts_.end()) {
        return nullptr;
    }
    Layout layout = build_layout(ident, width, height);
    auto inserted = layouts_.emplace(ident, std::move(layout));
    ++created_;
    return &inserted.first->second;
}

Layout *Registry::get(const string &ident) {
    auto it = layouts_.find(ident);
    return it == layouts_.end() ? nullptr : &it->second;
}

Frame *Registry::find_frame(Layout &layout, const string &photo) {
    auto it = layout.frames.find(photo);
    return it == layout.frames.end() ? nullptr : &it->second;
}

bool Registry::has_frame(const Layout &layout, const string &photo) const {
    return layout.frames.find(photo) != layout.frames.end();
}

void Registry::put(Layout &layout, const Frame &frame) {
    layout.frames[frame.photo] = frame;
}

bool Registry::drop(Layout &layout, const string &photo) {
    return layout.frames.erase(photo) > 0;
}

int Registry::frame_count(const Layout &layout) const {
    return static_cast<int>(layout.frames.size());
}

int Registry::layout_count() const {
    return static_cast<int>(layouts_.size());
}

int Registry::total_frames() const {
    int total = 0;
    for (const auto &entry : layouts_) {
        total += static_cast<int>(entry.second.frames.size());
    }
    return total;
}

int Registry::touch() {
    ++mutations_;
    return mutations_;
}

}  // namespace engine
