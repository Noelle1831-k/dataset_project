#include "app.hpp"

std::vector<std::tuple<char, int, int>> ranked_moves(const State &state, int x, int y) {
    std::vector<std::tuple<char, int, int>> options;
    const char directions[4] = {'U', 'R', 'D', 'L'};
    for (int index = 0; index < 4; index += 1) {
        char direction = directions[index];
        int nx = x;
        int ny = y;
        if (direction == 'U') {
            ny -= 1;
        } else if (direction == 'R') {
            nx += 1;
        } else if (direction == 'D') {
            ny += 1;
        } else {
            nx -= 1;
        }
        if (!state.in_bounds(nx, ny) || state.wall_at(nx, ny)) {
            continue;
        }
        options.push_back(std::make_tuple(direction, nx, ny));
    }
    int goal_x = state.goal_x;
    int goal_y = state.goal_y;
    std::sort(options.begin(), options.end(),
        [goal_x, goal_y](const std::tuple<char, int, int> &a,
                         const std::tuple<char, int, int> &b) {
            int ax = std::get<1>(a);
            int ay = std::get<2>(a);
            int bx = std::get<1>(b);
            int by = std::get<2>(b);
            int da = std::abs(ax - goal_x) + std::abs(ay - goal_y);
            int db = std::abs(bx - goal_x) + std::abs(by - goal_y);
            if (da != db) {
                return da < db;
            }
            if (ay != by) {
                return ay < by;
            }
            return ax < bx;
        });
    return options;
}

int optimal_distance(const State &state) {
    if (!state.active) {
        return -1;
    }
    typedef std::tuple<int, int, int> Node;
    std::priority_queue<Node, std::vector<Node>, std::greater<Node>> frontier;
    std::vector<int> distance(state.width * state.height, -1);
    frontier.push(std::make_tuple(0, state.start_y, state.start_x));
    while (!frontier.empty()) {
        Node node = frontier.top();
        frontier.pop();
        int steps = std::get<0>(node);
        int y = std::get<1>(node);
        int x = std::get<2>(node);
        int index = y * state.width + x;
        if (distance[index] != -1) {
            continue;
        }
        distance[index] = steps;
        if (state.is_goal(x, y)) {
            return steps;
        }
        std::vector<std::tuple<char, int, int>> moves = ranked_moves(state, x, y);
        for (std::size_t cursor = 0; cursor < moves.size(); cursor += 1) {
            int nx = std::get<1>(moves[cursor]);
            int ny = std::get<2>(moves[cursor]);
            int next_index = ny * state.width + nx;
            if (distance[next_index] == -1) {
                frontier.push(std::make_tuple(steps + 1, ny, nx));
            }
        }
    }
    return -1;
}
