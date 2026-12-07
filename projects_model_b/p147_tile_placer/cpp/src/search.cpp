#include "common.hpp"

#include <algorithm>

using namespace std;
using namespace engine;

vector<const PlayerState *> engine::ranking(const Registry &registry) {
    vector<const PlayerState *> states;
    for (int pid = 1; pid <= registry.player_count; ++pid) {
        states.push_back(&registry.player(pid));
    }
    sort(states.begin(), states.end(), [](const PlayerState *left, const PlayerState *right) {
        if (left->score != right->score) {
            return left->score > right->score;
        }
        if (left->placements != right->placements) {
            return left->placements > right->placements;
        }
        return left->pid < right->pid;
    });
    return states;
}

vector<Placement> engine::occupied_cells(const Registry &registry) {
    vector<Placement> seen;
    for (int row = 0; row < registry.rows; ++row) {
        for (int col = 0; col < registry.cols; ++col) {
            const Placement *item = registry.cell(row, col);
            if (item != nullptr) {
                seen.push_back(*item);
            }
        }
    }
    return seen;
}

string engine::render_cell(const Placement *placement) {
    if (placement == nullptr) {
        return "";
    }
    return "CELL row=" + to_string(placement->row) + " col=" + to_string(placement->col) +
           " tile=" + placement->tile + " player=" + to_string(placement->player) +
           " points=" + to_string(placement->points);
}

vector<string> engine::leaderboard_lines(const Registry &registry) {
    vector<string> lines;
    lines.push_back("LEADERBOARD players=" + to_string(registry.player_count));
    const vector<const PlayerState *> entries = ranking(registry);
    for (size_t index = 0; index < entries.size(); ++index) {
        const PlayerState *state = entries[index];
        lines.push_back("RANK " + to_string(index + 1) + " player=" + to_string(state->pid) +
                        " score=" + to_string(state->score) +
                        " placements=" + to_string(state->placements) +
                        " best=" + to_string(state->best));
    }
    return lines;
}
