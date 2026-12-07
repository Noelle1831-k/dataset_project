#include "app.hpp"

#include <cstdlib>

Canvas::Canvas(int w, int h) : width(w), height(h), cells(static_cast<size_t>(w * h), 0) {}

int Canvas::index(int x, int y) const {
    return y * width + x;
}

bool Canvas::inside(int x, int y) const {
    return x >= 0 && x < width && y >= 0 && y < height;
}

int Canvas::get(int x, int y) const {
    return cells[static_cast<size_t>(index(x, y))];
}

void Canvas::put(int x, int y, int value) {
    cells[static_cast<size_t>(index(x, y))] = value;
}

std::vector<int> Canvas::cloneCells() const {
    return cells;
}

bool Canvas::fillFrom(const std::vector<int> &other) {
    if (other.size() != cells.size()) {
        return false;
    }
    for (size_t i = 0; i < cells.size(); i += 1) {
        cells[i] = other[i];
    }
    return true;
}

int Pattern::cell(int px, int py) const {
    return cells[static_cast<size_t>(py * width + px)];
}

bool PatternLibrary::add(const Pattern &pattern) {
    if (patterns.find(pattern.name) != patterns.end()) {
        return false;
    }
    patterns[pattern.name] = pattern;
    return true;
}

const Pattern *PatternLibrary::find(const std::string &name) const {
    std::map<std::string, Pattern>::const_iterator it = patterns.find(name);
    if (it == patterns.end()) {
        return nullptr;
    }
    return &it->second;
}

int PatternLibrary::count() const {
    return static_cast<int>(patterns.size());
}

Canvas *makeCanvas(long long width, long long height) {
    if (!validDims(width, height)) {
        return nullptr;
    }
    int w = static_cast<int>(width);
    int h = static_cast<int>(height);
    return new Canvas(w, h);
}

bool makePattern(const std::string &name, long long width, long long height,
                 const std::vector<int> &cells, Pattern &out) {
    if (!validPatternDims(width, height)) {
        return false;
    }
    int w = static_cast<int>(width);
    int h = static_cast<int>(height);
    if (static_cast<int>(cells.size()) != w * h) {
        return false;
    }
    if (name.empty() || name.size() > 16) {
        return false;
    }
    out.name = name;
    out.width = w;
    out.height = h;
    out.cells = cells;
    return true;
}

bool insideLL(const Canvas *canvas, long long x, long long y) {
    if (canvas == nullptr) {
        return false;
    }
    if (x < 0 || y < 0) {
        return false;
    }
    if (x >= canvas->width || y >= canvas->height) {
        return false;
    }
    return true;
}
