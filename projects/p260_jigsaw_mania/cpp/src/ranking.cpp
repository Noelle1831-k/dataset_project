#include "app.hpp"

#include <algorithm>

namespace jigsaw {

namespace {

struct KeyedPiece {
    int key[3];
    int pid;
};

bool keyLess(const KeyedPiece &left, const KeyedPiece &right) {
    for (int i = 0; i < 3; ++i) {
        if (left.key[i] != right.key[i]) {
            return left.key[i] < right.key[i];
        }
    }
    return false;
}

bool descGreater(int left, int right) {
    return left > right;
}

bool pairLess(const std::pair<int, int> &left, const std::pair<int, int> &right) {
    if (left.first != right.first) {
        return left.first < right.first;
    }
    return left.second < right.second;
}

}  // namespace

std::vector<int> correctIds(const Board &board) {
    std::vector<int> ids;
    for (std::size_t i = 0; i < board.pieces.size(); ++i) {
        if (board.pieces[i].isCorrect()) {
            ids.push_back(board.pieces[i].pid);
        }
    }
    return ids;
}

std::vector<int> rankDesc(const std::vector<int> &ids, int limit) {
    std::vector<int> ordered = ids;
    std::sort(ordered.begin(), ordered.end(), descGreater);
    std::vector<int> kept;
    if (limit <= 0) {
        return kept;
    }
    for (std::size_t i = 0; i < ordered.size(); ++i) {
        if (static_cast<int>(kept.size()) >= limit) {
            break;
        }
        kept.push_back(ordered[i]);
    }
    return kept;
}

int bestId(const Board &board) {
    std::vector<int> candidates = correctIds(board);
    int best = 0;
    for (std::size_t i = 0; i < candidates.size(); ++i) {
        if (candidates[i] > best) {
            best = candidates[i];
        }
    }
    return best;
}

void rankKey(const Piece &piece, int homeIndex, int key[3]) {
    key[0] = piece.isCorrect() ? 0 : 1;
    if (piece.placed < 0) {
        key[1] = 1 << 20;
    } else {
        int diff = piece.placed - homeIndex;
        if (diff < 0) {
            diff = -diff;
        }
        key[1] = diff;
    }
    key[2] = piece.pid;
}

std::vector<int> orderedPieces(const Board &board) {
    std::vector<KeyedPiece> scored;
    for (std::size_t i = 0; i < board.pieces.size(); ++i) {
        const Piece &piece = board.pieces[i];
        int home = piece.homeR * board.cols + piece.homeC;
        KeyedPiece entry;
        rankKey(piece, home, entry.key);
        entry.pid = piece.pid;
        scored.push_back(entry);
    }
    std::sort(scored.begin(), scored.end(), keyLess);
    std::vector<int> ordered;
    for (std::size_t i = 0; i < scored.size(); ++i) {
        ordered.push_back(scored[i].pid);
    }
    return ordered;
}

std::vector<int> topKByRotation(const Board &board, int limit) {
    std::vector<std::pair<int, int> > candidates;
    for (std::size_t i = 0; i < board.pieces.size(); ++i) {
        const Piece &piece = board.pieces[i];
        if (piece.placed < 0) {
            continue;
        }
        candidates.push_back(std::make_pair(piece.rot, piece.pid));
    }
    std::sort(candidates.begin(), candidates.end(), pairLess);
    std::vector<int> kept;
    for (std::size_t i = 0; i < candidates.size(); ++i) {
        if (static_cast<int>(kept.size()) >= limit) {
            break;
        }
        kept.push_back(candidates[i].second);
    }
    return kept;
}

}  // namespace jigsaw
