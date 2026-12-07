#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

Frame build_frame(const string &photo, int x, int y, int w, int h, int border, int zorder) {
    Frame frame;
    frame.photo = photo;
    frame.x = x;
    frame.y = y;
    frame.w = w;
    frame.h = h;
    frame.border = border;
    frame.zorder = zorder;
    return frame;
}

Layout build_layout(const string &ident, int width, int height) {
    Layout layout;
    layout.ident = ident;
    layout.width = width;
    layout.height = height;
    return layout;
}

bool frame_fits(const Layout &layout, int x, int y, int w, int h) {
    if (x < limits::coord_min || y < limits::coord_min) {
        return false;
    }
    return x + w <= layout.width && y + h <= layout.height;
}

bool zorder_free(const Layout &layout, int zorder, const string &skip) {
    for (const auto &entry : layout.frames) {
        const Frame &frame = entry.second;
        if (!skip.empty() && frame.photo == skip) {
            continue;
        }
        if (frame.zorder == zorder) {
            return false;
        }
    }
    return true;
}

int first_free_zorder(const Layout &layout) {
    for (int slot = limits::zorder_min; slot <= limits::zorder_max; ++slot) {
        bool used = false;
        for (const auto &entry : layout.frames) {
            if (entry.second.zorder == slot) {
                used = true;
                break;
            }
        }
        if (!used) {
            return slot;
        }
    }
    return -1;
}

unordered_map<string, Frame> snapshot_frames(const Layout &layout) {
    unordered_map<string, Frame> copy;
    copy.reserve(layout.frames.size());
    for (const auto &entry : layout.frames) {
        copy.emplace(entry.first, entry.second.clone());
    }
    return copy;
}

}  // namespace engine
