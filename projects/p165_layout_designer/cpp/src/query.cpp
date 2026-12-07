#include "app.hpp"

namespace layout {

namespace {

std::string format_shape(const Shape &item) {
    return "SHAPE " + item.id + " " + std::to_string(item.x) + " " +
           std::to_string(item.y) + " " + std::to_string(item.w) + " " +
           std::to_string(item.h) + " " + std::to_string(item.layer);
}

}  // namespace

std::vector<std::string> select_ids(const std::vector<Shape> &shapes, int x, int y,
                                    int w, int h) {
    std::vector<std::string> ids;
    for (std::size_t i = 0; i < shapes.size(); i += 1) {
        if (bbox_contains(shapes[i], x, y, w, h)) {
            ids.push_back(shapes[i].id);
        }
    }
    std::sort(ids.begin(), ids.end());
    return ids;
}

std::string format_select(const std::vector<std::string> &ids) {
    if (ids.empty()) {
        return "SEL 0 -";
    }
    std::string text = "SEL " + std::to_string(ids.size()) + " ";
    for (std::size_t i = 0; i < ids.size(); i += 1) {
        if (i > 0) {
            text.push_back(',');
        }
        text += ids[i];
    }
    return text;
}

void apply_select(State &state, const std::vector<std::string> &tokens,
                  std::vector<std::string> &out) {
    if (tokens.size() != 5) {
        out.push_back("ERR ARG");
        return;
    }
    int x = 0;
    int y = 0;
    int w = 0;
    int h = 0;
    int status = parse_int(tokens[1], 0, COORD_MAX, x);
    if (status == OK_STATUS) {
        status = parse_int(tokens[2], 0, COORD_MAX, y);
    }
    if (status == OK_STATUS) {
        status = parse_int(tokens[3], 1, SIZE_LIMIT, w);
    }
    if (status == OK_STATUS) {
        status = parse_int(tokens[4], 1, SIZE_LIMIT, h);
    }
    if (status != OK_STATUS) {
        out.push_back(int_error(status));
        return;
    }
    std::vector<std::string> ids = select_ids(state.shapes, x, y, w, h);
    out.push_back(format_select(ids));
}

void apply_export(State &state, const std::vector<std::string> &tokens,
                  std::vector<std::string> &out) {
    if (tokens.size() != 1) {
        out.push_back("ERR ARG");
        return;
    }
    std::vector<Shape> ordered = state.shapes;
    int index = 1;
    while (index < static_cast<int>(ordered.size())) {
        int cursor = index;
        Shape held = ordered[static_cast<std::size_t>(cursor)];
        while (cursor > 0 &&
               ordered[static_cast<std::size_t>(cursor - 1)].id > held.id) {
            ordered[static_cast<std::size_t>(cursor)] =
                ordered[static_cast<std::size_t>(cursor - 1)];
            cursor -= 1;
        }
        ordered[static_cast<std::size_t>(cursor)] = held;
        index += 1;
    }
    out.push_back("EXPORT " + std::to_string(ordered.size()));
    for (std::size_t i = 0; i < ordered.size(); i += 1) {
        out.push_back(format_shape(ordered[i]));
    }
}

}  // namespace layout
