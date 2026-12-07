#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

bool Registry::add(const Board& board) {
    return items_.emplace(board.board_id, board).second;
}

Board* Registry::get(const std::string& board_id) {
    auto found = items_.find(board_id);
    return found == items_.end() ? nullptr : &found->second;
}

bool Registry::remove(const std::string& board_id) {
    return items_.erase(board_id) > 0;
}

std::vector<const Board*> Registry::all_boards() const {
    std::vector<const Board*> boards;
    boards.reserve(count());
    for (const auto& entry : items_) {
        boards.push_back(&entry.second);
    }
    sort(boards.begin(), boards.end(), [](const Board* left, const Board* right) {
        return left->board_id < right->board_id;
    });
    return boards;
}

std::size_t Registry::count() const {
    return items_.size();
}

Snapshot Registry::snapshot() const {
    Snapshot copy;
    for (const auto& entry : items_) {
        copy.emplace(entry.first, entry.second);
    }
    return copy;
}

void Registry::restore(const Snapshot& snapshot) {
    items_.clear();
    for (const auto& entry : snapshot) {
        items_.emplace(entry.first, entry.second);
    }
}

}  // namespace engine
