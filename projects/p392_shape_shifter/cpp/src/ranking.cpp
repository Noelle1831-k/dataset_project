#include "app.hpp"

RankEntry contribution(const Game &game, const Piece &piece) {
    RankEntry entry;
    entry.id = piece.id;
    entry.score = 0;
    entry.hit = 0;
    entry.off = 0;
    if (!piece.placed) {
        return entry;
    }
    std::vector<std::pair<int, int> > cells = piece_cells(piece);
    for (std::size_t index = 0; index < cells.size(); ++index) {
        int x = cells[index].first;
        int y = cells[index].second;
        if (!in_board(game, x, y)) {
            continue;
        }
        if (game.target[static_cast<std::size_t>(y)]
                       [static_cast<std::size_t>(x)]) {
            entry.hit += 1;
        } else {
            entry.off += 1;
        }
    }
    entry.score = entry.hit * 10 - entry.off * 3;
    return entry;
}

std::vector<RankEntry> rank_pieces(const Game &game, std::size_t limit) {
    std::vector<RankEntry> entries;
    for (std::map<int, Piece>::const_iterator it = game.pieces.begin();
         it != game.pieces.end(); ++it) {
        if (!it->second.placed) {
            continue;
        }
        entries.push_back(contribution(game, it->second));
    }
    std::sort(entries.begin(), entries.end(),
        [](const RankEntry &left, const RankEntry &right) {
            if (left.score != right.score) {
                return left.score > right.score;
            }
            return left.id < right.id;
        });
    std::vector<RankEntry> result;
    for (std::size_t index = 0; index < entries.size(); ++index) {
        if (index >= limit) {
            break;
        }
        result.push_back(entries[index]);
    }
    return result;
}

const RankEntry *winner(const Game &game, RankEntry &storage) {
    std::vector<RankEntry> ranked = rank_pieces(game, 1);
    if (ranked.empty()) {
        return nullptr;
    }
    storage = ranked[0];
    return &storage;
}
