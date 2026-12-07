#include "app.hpp"

#include <algorithm>

namespace app {

namespace {

const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

}  // namespace

std::vector<Component> labelComponents(const Canvas &canvas) {
    std::vector<Component> comps;
    std::vector<char> seen(static_cast<std::size_t>(canvas.w) * canvas.h, 0);
    for (int y = 0; y < canvas.h; ++y) {
        for (int x = 0; x < canvas.w; ++x) {
            if (canvasGet(canvas, x, y) != 1) {
                continue;
            }
            int seed = canvasIndex(canvas, x, y);
            if (seen[static_cast<std::size_t>(seed)]) {
                continue;
            }
            Component comp;
            comp.area = 0;
            comp.minx = x;
            comp.miny = y;
            seen[static_cast<std::size_t>(seed)] = 1;
            std::vector<int> stack;
            stack.push_back(x);
            stack.push_back(y);
            while (!stack.empty()) {
                int cy = stack.back();
                stack.pop_back();
                int cx = stack.back();
                stack.pop_back();
                comp.area += 1;
                if (cx < comp.minx) {
                    comp.minx = cx;
                }
                if (cy < comp.miny) {
                    comp.miny = cy;
                }
                for (int d = 0; d < 4; ++d) {
                    int nx = cx + DIRS[d][0];
                    int ny = cy + DIRS[d][1];
                    if (!canvasInside(canvas, nx, ny)) {
                        continue;
                    }
                    if (canvasGet(canvas, nx, ny) != 1) {
                        continue;
                    }
                    int idx = canvasIndex(canvas, nx, ny);
                    if (seen[static_cast<std::size_t>(idx)]) {
                        continue;
                    }
                    seen[static_cast<std::size_t>(idx)] = 1;
                    stack.push_back(nx);
                    stack.push_back(ny);
                }
            }
            comps.push_back(comp);
        }
    }
    return comps;
}

bool componentLess(const Component &left, const Component &right) {
    if (left.area != right.area) {
        return left.area > right.area;
    }
    if (left.miny != right.miny) {
        return left.miny < right.miny;
    }
    return left.minx < right.minx;
}

std::vector<Component> rankComponents(const Canvas &canvas, int depth) {
    std::vector<Component> comps = labelComponents(canvas);
    std::sort(comps.begin(), comps.end(), componentLess);
    if (depth < static_cast<int>(comps.size())) {
        comps.resize(static_cast<std::size_t>(depth));
    }
    return comps;
}

std::string rankLine(const Canvas &canvas, int depth) {
    std::vector<Component> comps = rankComponents(canvas, depth);
    std::string text = "RANK " + std::to_string(comps.size());
    for (std::size_t i = 0; i < comps.size(); ++i) {
        text += " ";
        text += std::to_string(comps[i].area);
        text += ":";
        text += std::to_string(comps[i].minx);
        text += ",";
        text += std::to_string(comps[i].miny);
    }
    return text;
}

}  // namespace app
