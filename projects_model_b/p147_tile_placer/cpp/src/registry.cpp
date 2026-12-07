#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::initialize(int new_rows, int new_cols, int players, i64 new_target) {
    initialized = true;
    rows = new_rows;
    cols = new_cols;
    player_count = players;
    target = new_target;
    turn = 1;
    board_ = {};
    players_.clear();
    for (int pid = 1; pid <= players; ++pid) {
        PlayerState state;
        state.pid = pid;
        players_[pid] = state;
    }
    placements_ = 0;
    removals_ = 0;
    rollbacks_ = 0;
    tile_counts_ = {};
}

void Registry::ensure_ready() const {
    if (!initialized) {
        throw CliError("NOINIT");
    }
}

int Registry::filled() const {
    int total = 0;
    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < cols; ++col) {
            if (board_[row][col].occupied) {
                ++total;
            }
        }
    }
    return total;
}

PlayerState &Registry::player(int pid) {
    return players_.at(pid);
}

const PlayerState &Registry::player(int pid) const {
    return players_.at(pid);
}

const Placement *Registry::cell(int row, int col) const {
    if (row < 0 || col < 0 || row >= rows || col >= cols) {
        return nullptr;
    }
    const Cell &slot = board_[row][col];
    return slot.occupied ? &slot.placement : nullptr;
}

vector<Placement> Registry::adjacent(int row, int col) const {
    static const int steps[4][2] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
    vector<Placement> found;
    for (const auto &step : steps) {
        const Placement *item = cell(row + step[0], col + step[1]);
        if (item != nullptr) {
            found.push_back(*item);
        }
    }
    return found;
}

int Registry::run_length(int row, int col, int dr, int dc, const string &tile) const {
    int total = 0;
    int cur_row = row + dr;
    int cur_col = col + dc;
    while (cur_row >= 0 && cur_row < rows && cur_col >= 0 && cur_col < cols) {
        const Placement *item = cell(cur_row, cur_col);
        if (item == nullptr || item->tile != tile) {
            break;
        }
        ++total;
        cur_row += dr;
        cur_col += dc;
    }
    return total;
}

void Registry::add_placement(const Placement &placement) {
    Cell &slot = board_[placement.row][placement.col];
    slot.occupied = true;
    slot.placement = placement;
    PlayerState &state = players_.at(placement.player);
    state.score += placement.points;
    ++state.placements;
    state.best = max(state.best, placement.points);
    ++state.tiles[placement.tile];
    ++placements_;
    const int index = tile_index(placement.tile);
    if (index >= 0) {
        ++tile_counts_[static_cast<size_t>(index)];
    }
}

Placement Registry::drop_placement(int row, int col) {
    Cell &slot = board_[row][col];
    Placement placement = slot.placement;
    slot.occupied = false;
    slot.placement = Placement{};
    PlayerState &state = players_.at(placement.player);
    state.score -= placement.points;
    --state.placements;
    const auto found = state.tiles.find(placement.tile);
    if (found != state.tiles.end()) {
        --found->second;
        if (found->second == 0) {
            state.tiles.erase(found);
        }
    }
    ++removals_;
    const int index = tile_index(placement.tile);
    if (index >= 0) {
        --tile_counts_[static_cast<size_t>(index)];
    }
    return placement;
}

Snapshot Registry::snapshot() const {
    Snapshot image;
    image.initialized = initialized;
    image.rows = rows;
    image.cols = cols;
    image.player_count = player_count;
    image.target = target;
    image.turn = turn;
    image.board = board_;
    image.players = players_;
    image.placements = placements_;
    image.removals = removals_;
    image.rollbacks = rollbacks_;
    image.tile_counts = tile_counts_;
    return image;
}

void Registry::restore(const Snapshot &image) {
    initialized = image.initialized;
    rows = image.rows;
    cols = image.cols;
    player_count = image.player_count;
    target = image.target;
    turn = image.turn;
    board_ = image.board;
    players_ = image.players;
    placements_ = image.placements;
    removals_ = image.removals;
    rollbacks_ = image.rollbacks;
    tile_counts_ = image.tile_counts;
}

void Registry::note_rollback() {
    ++rollbacks_;
}

i64 Registry::tile_count(int index) const {
    if (index < 0 || index >= static_cast<int>(tile_counts_.size())) {
        return 0;
    }
    return tile_counts_[static_cast<size_t>(index)];
}
