#include "app.hpp"

namespace layout {

void apply_grid(State &state, const std::vector<std::string> &tokens,
                std::vector<std::string> &out) {
    if (tokens.size() != 2) {
        out.push_back("ERR ARG");
        return;
    }
    int cell = 0;
    int status = parse_int(tokens[1], 0, GRID_MAX, cell);
    if (status != OK_STATUS) {
        out.push_back(int_error(status));
        return;
    }
    history_push(state, "GRID");
    state.grid = cell;
    out.push_back("OK GRID " + std::to_string(cell));
}

void apply_define(State &state, const std::vector<std::string> &tokens,
                   std::vector<std::string> &out) {
    if (tokens.size() != 7) {
        out.push_back("ERR ARG");
        return;
    }
    if (!valid_id(tokens[1])) {
        out.push_back("ERR ARG");
        return;
    }
    int x = 0;
    int y = 0;
    int w = 0;
    int h = 0;
    int layer = 0;
    int status = parse_int(tokens[2], 0, COORD_MAX, x);
    if (status == OK_STATUS) {
        status = parse_int(tokens[3], 0, COORD_MAX, y);
    }
    if (status == OK_STATUS) {
        status = parse_int(tokens[4], 1, SIZE_LIMIT, w);
    }
    if (status == OK_STATUS) {
        status = parse_int(tokens[5], 1, SIZE_LIMIT, h);
    }
    if (status == OK_STATUS) {
        status = parse_int(tokens[6], 0, LAYER_MAX, layer);
    }
    if (status != OK_STATUS) {
        out.push_back(int_error(status));
        return;
    }
    if (find_index(state.shapes, tokens[1]) >= 0) {
        out.push_back("ERR DUPLICATE");
        return;
    }
    if (static_cast<int>(state.shapes.size()) >= MAX_SHAPES) {
        out.push_back("ERR LIMIT");
        return;
    }
    history_push(state, "DEFINE");
    state.shapes.push_back(Shape{tokens[1], x, y, w, h, layer});
    out.push_back("OK DEFINE " + tokens[1]);
}

void apply_move(State &state, const std::vector<std::string> &tokens,
                std::vector<std::string> &out) {
    if (tokens.size() != 4) {
        out.push_back("ERR ARG");
        return;
    }
    if (!valid_id(tokens[1])) {
        out.push_back("ERR ARG");
        return;
    }
    int x = 0;
    int y = 0;
    int status = parse_int(tokens[2], 0, COORD_MAX, x);
    if (status == OK_STATUS) {
        status = parse_int(tokens[3], 0, COORD_MAX, y);
    }
    if (status != OK_STATUS) {
        out.push_back(int_error(status));
        return;
    }
    int index = find_index(state.shapes, tokens[1]);
    if (index < 0) {
        out.push_back("ERR NOT_FOUND");
        return;
    }
    history_push(state, "MOVE");
    state.shapes[static_cast<std::size_t>(index)].x = x;
    state.shapes[static_cast<std::size_t>(index)].y = y;
    out.push_back("OK MOVE " + tokens[1]);
}

void apply_resize(State &state, const std::vector<std::string> &tokens,
                  std::vector<std::string> &out) {
    if (tokens.size() != 4) {
        out.push_back("ERR ARG");
        return;
    }
    if (!valid_id(tokens[1])) {
        out.push_back("ERR ARG");
        return;
    }
    int w = 0;
    int h = 0;
    int status = parse_int(tokens[2], 1, SIZE_LIMIT, w);
    if (status == OK_STATUS) {
        status = parse_int(tokens[3], 1, SIZE_LIMIT, h);
    }
    if (status != OK_STATUS) {
        out.push_back(int_error(status));
        return;
    }
    int index = find_index(state.shapes, tokens[1]);
    if (index < 0) {
        out.push_back("ERR NOT_FOUND");
        return;
    }
    history_push(state, "RESIZE");
    state.shapes[static_cast<std::size_t>(index)].w = w;
    state.shapes[static_cast<std::size_t>(index)].h = h;
    out.push_back("OK RESIZE " + tokens[1]);
}

void apply_align(State &state, const std::vector<std::string> &tokens,
                 std::vector<std::string> &out) {
    if (tokens.size() < 4) {
        out.push_back("ERR ARG");
        return;
    }
    std::string axis;
    for (std::size_t i = 0; i < tokens[1].size(); i += 1) {
        char ch = tokens[1][i];
        axis.push_back((ch >= 'a' && ch <= 'z') ? static_cast<char>(ch - 'a' + 'A') : ch);
    }
    if (axis != "X" && axis != "Y") {
        out.push_back("ERR ARG");
        return;
    }
    if (!valid_id(tokens[2])) {
        out.push_back("ERR ARG");
        return;
    }
    for (std::size_t i = 3; i < tokens.size(); i += 1) {
        if (!valid_id(tokens[i])) {
            out.push_back("ERR ARG");
            return;
        }
    }
    int anchor = find_index(state.shapes, tokens[2]);
    if (anchor < 0) {
        out.push_back("ERR NOT_FOUND");
        return;
    }
    std::vector<int> targets;
    for (std::size_t i = 3; i < tokens.size(); i += 1) {
        int index = find_index(state.shapes, tokens[i]);
        if (index < 0) {
            out.push_back("ERR NOT_FOUND");
            return;
        }
        targets.push_back(index);
    }
    history_push(state, "ALIGN");
    int base = (axis == "X") ? state.shapes[static_cast<std::size_t>(anchor)].x
                             : state.shapes[static_cast<std::size_t>(anchor)].y;
    for (std::size_t i = 0; i < targets.size(); i += 1) {
        Shape &item = state.shapes[static_cast<std::size_t>(targets[i])];
        if (axis == "X") {
            item.x = base;
        } else {
            item.y = base;
        }
    }
    out.push_back("OK ALIGN " + std::to_string(targets.size()));
}

}  // namespace layout
