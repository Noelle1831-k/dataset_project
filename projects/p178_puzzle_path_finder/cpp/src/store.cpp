#include "app.hpp"

State::State() {
    active = false;
    width = 0;
    height = 0;
    start_x = 0;
    start_y = 0;
    goal_x = 0;
    goal_y = 0;
    pos_x = 0;
    pos_y = 0;
    arrow_count = 0;
    wall_count = 0;
    moves = 0;
    won = false;
    commands = 0;
    valid = 0;
    errors = 0;
    levels = 0;
    places = 0;
    rotates = 0;
    steps = 0;
    undos = 0;
    wins = 0;
}

void State::reset(int w, int h, int sx, int sy, int gx, int gy,
                  const std::vector<std::pair<int, int>> &wall_pairs) {
    active = true;
    width = w;
    height = h;
    start_x = sx;
    start_y = sy;
    goal_x = gx;
    goal_y = gy;
    pos_x = sx;
    pos_y = sy;
    walls.assign(h, std::vector<bool>(w, false));
    arrows.assign(h, std::vector<char>(w, '\0'));
    arrow_count = 0;
    wall_count = static_cast<int>(wall_pairs.size());
    moves = 0;
    won = false;
    history.clear();
    for (std::size_t index = 0; index < wall_pairs.size(); index += 1) {
        int wx = wall_pairs[index].first;
        int wy = wall_pairs[index].second;
        walls[wy][wx] = true;
    }
}

bool State::in_bounds(int x, int y) const {
    return x >= 0 && x < width && y >= 0 && y < height;
}

bool State::wall_at(int x, int y) const {
    if (!in_bounds(x, y)) {
        return true;
    }
    return walls[y][x];
}

char State::arrow_at(int x, int y) const {
    if (!in_bounds(x, y)) {
        return '\0';
    }
    return arrows[y][x];
}

void State::set_arrow(int x, int y, char direction) {
    if (!in_bounds(x, y)) {
        return;
    }
    char old = arrows[y][x];
    if (old != '\0' && direction == '\0') {
        arrow_count -= 1;
    } else if (old == '\0' && direction != '\0') {
        arrow_count += 1;
    }
    arrows[y][x] = direction;
}

bool State::is_goal(int x, int y) const {
    return x == goal_x && y == goal_y;
}

bool State::coord_inside(int x, int y) const {
    return ::in_bounds(width, height, x, y);
}
