#include "app.hpp"

std::string do_init(State &state, const std::vector<std::string> &args) {
    if (args.size() < 6 || (args.size() - 6) % 2 != 0) {
        return "ERR BAD_ARGS";
    }
    long long values[6];
    for (int index = 0; index < 6; index += 1) {
        if (!parse_int(args[index], values[index])) {
            return "ERR BAD_NUM";
        }
    }
    int width = static_cast<int>(values[0]);
    int height = static_cast<int>(values[1]);
    int sx = static_cast<int>(values[2]);
    int sy = static_cast<int>(values[3]);
    int gx = static_cast<int>(values[4]);
    int gy = static_cast<int>(values[5]);
    if (!in_bounds(width, height, sx, sy) ||
        !in_bounds(width, height, gx, gy)) {
        return "ERR RANGE";
    }
    if (width < 1 || height < 1) {
        return "ERR RANGE";
    }
    if (width > 40 || height > 40) {
        return "ERR RANGE";
    }
    if (sx == gx && sy == gy) {
        return "ERR SAME_POINT";
    }
    std::vector<std::pair<int, int>> wall_pairs;
    std::set<std::pair<int, int>> seen;
    std::size_t offset = 6;
    while (offset < args.size()) {
        long long wx_value = 0;
        long long wy_value = 0;
        if (!parse_int(args[offset], wx_value) ||
            !parse_int(args[offset + 1], wy_value)) {
            return "ERR BAD_NUM";
        }
        int wx = static_cast<int>(wx_value);
        int wy = static_cast<int>(wy_value);
        if (!in_bounds(width, height, wx, wy)) {
            return "ERR RANGE";
        }
        std::pair<int, int> pair(wx, wy);
        if (seen.find(pair) != seen.end()) {
            return "ERR DUP_WALL";
        }
        if ((wx == sx && wy == sy) || (wx == gx && wy == gy)) {
            return "ERR OCCUPIED";
        }
        seen.insert(pair);
        wall_pairs.push_back(std::make_pair(wx - 1, wy - 1));
        offset += 2;
    }
    state.reset(width, height, sx - 1, sy - 1, gx - 1, gy - 1, wall_pairs);
    history_clear(state);
    state.levels += 1;
    return "OK INIT w=" + std::to_string(width) +
        " h=" + std::to_string(height) +
        " start=" + std::to_string(sx) + "," + std::to_string(sy) +
        " goal=" + std::to_string(gx) + "," + std::to_string(gy) +
        " walls=" + std::to_string(wall_pairs.size());
}

std::string do_place(State &state, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR BAD_ARGS";
    }
    long long x_value = 0;
    long long y_value = 0;
    if (!parse_int(args[0], x_value) || !parse_int(args[1], y_value)) {
        return "ERR BAD_ARGS";
    }
    char direction = parse_dir(args[2]);
    if (direction == '\0') {
        return "ERR BAD_ARGS";
    }
    int x = static_cast<int>(x_value);
    int y = static_cast<int>(y_value);
    if (!state.coord_inside(x, y)) {
        return "ERR RANGE";
    }
    int px = x - 1;
    int py = y - 1;
    if (state.wall_at(px, py) || state.is_goal(px, py) ||
        state.arrow_at(px, py) != '\0') {
        return "ERR OCCUPIED";
    }
    state.set_arrow(px, py, direction);
    Action action = {'P', px, py, '\0', 0, 0};
    history_push(state, action);
    state.places += 1;
    return "OK PLACE " + std::to_string(x) + " " + std::to_string(y) +
        " " + std::string(1, direction) +
        " arrows=" + std::to_string(state.arrow_count);
}

std::string do_rotate(State &state, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "ERR BAD_ARGS";
    }
    long long x_value = 0;
    long long y_value = 0;
    if (!parse_int(args[0], x_value) || !parse_int(args[1], y_value)) {
        return "ERR BAD_ARGS";
    }
    int x = static_cast<int>(x_value);
    int y = static_cast<int>(y_value);
    if (!state.coord_inside(x, y)) {
        return "ERR RANGE";
    }
    int px = x - 1;
    int py = y - 1;
    char before = state.arrow_at(px, py);
    if (before == '\0') {
        return "ERR NO_ARROW";
    }
    char after = rotate_dir(before);
    state.set_arrow(px, py, after);
    Action action = {'R', px, py, before, 0, 0};
    history_push(state, action);
    state.rotates += 1;
    return "OK ROTATE " + std::to_string(x) + " " + std::to_string(y) +
        " " + std::string(1, before) + "->" + std::string(1, after) +
        " arrows=" + std::to_string(state.arrow_count);
}

std::string do_step(State &state, const std::vector<std::string> &args) {
    if (!args.empty()) {
        return "ERR BAD_ARGS";
    }
    if (state.won) {
        return "ERR ALREADY_WON";
    }
    int px = state.pos_x;
    int py = state.pos_y;
    char direction = state.arrow_at(px, py);
    if (direction == '\0') {
        return "ERR NO_ARROW";
    }
    int nx = px;
    int ny = py;
    if (direction == 'U') {
        ny -= 1;
    } else if (direction == 'D') {
        ny += 1;
    } else if (direction == 'L') {
        nx -= 1;
    } else {
        nx += 1;
    }
    if (!state.in_bounds(nx, ny) || state.wall_at(nx, ny)) {
        return "ERR BLOCKED";
    }
    Action action = {'S', px, py, '\0', state.moves, state.won ? 1 : 0};
    history_push(state, action);
    state.pos_x = nx;
    state.pos_y = ny;
    state.moves += 1;
    state.steps += 1;
    if (state.is_goal(nx, ny)) {
        state.won = true;
        state.wins += 1;
        return "OK STEP pos=" + std::to_string(nx + 1) + "," +
            std::to_string(ny + 1) + " moves=" + std::to_string(state.moves) + " WIN";
    }
    return "OK STEP pos=" + std::to_string(nx + 1) + "," +
        std::to_string(ny + 1) + " moves=" + std::to_string(state.moves);
}
