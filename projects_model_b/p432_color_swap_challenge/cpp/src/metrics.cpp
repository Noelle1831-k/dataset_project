#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::progressBps(i64 cleared, i64 target) {
    if (target <= 0) {
        return 0;
    }
    return std::min<i64>(10000, (cleared * 10000) / target);
}

string engine::renderInit(const InitInfo& info) {
    ostringstream out;
    out << "INIT OK W=" << info.width << " H=" << info.height
        << " MOVES=" << info.moves << " TARGET=" << info.target;
    return out.str();
}

string engine::renderSwap(const SwapInfo& info) {
    ostringstream out;
    out << "SWAP OK CHAIN=" << info.chain << " CLEARED=" << info.cleared
        << " SCORE=" << info.score << " MOVES=" << info.moves;
    return out.str();
}

string engine::renderUndo(const UndoInfo& info) {
    ostringstream out;
    out << "UNDO OK MOVES=" << info.moves << " SCORE=" << info.score
        << " CLEARED=" << info.cleared;
    return out.str();
}

vector<string> engine::renderFilter(int color, const vector<CellPos>& positions) {
    vector<string> lines;
    ostringstream header;
    header << "FILTER COLOR=" << color << " COUNT=" << positions.size();
    lines.push_back(header.str());
    for (const CellPos& position : positions) {
        ostringstream row;
        row << "CELL x=" << position.x << " y=" << position.y << " c=" << position.color;
        lines.push_back(row.str());
    }
    return lines;
}

vector<string> engine::renderBoard(const Registry& registry) {
    vector<string> lines;
    ostringstream header;
    header << "BOARD W=" << registry.board.width << " H=" << registry.board.height;
    lines.push_back(header.str());
    for (int y = 0; y < registry.board.height; ++y) {
        ostringstream row;
        row << "ROW y=" << y;
        for (int x = 0; x < registry.board.width; ++x) {
            row << " " << registry.board.get(x, y);
        }
        lines.push_back(row.str());
    }
    ostringstream footer;
    footer << "STATUS ACTIVE=" << (registry.active ? 1 : 0) << " MOVES=" << registry.movesLeft
           << " SCORE=" << registry.score << " CLEARED=" << registry.cleared
           << " TARGET=" << registry.target;
    lines.push_back(footer.str());
    return lines;
}

string engine::renderStats(const Registry& registry, const vector<ColorRank>& top) {
    string topText = "-";
    if (!top.empty()) {
        ostringstream ranked;
        for (size_t index = 0; index < top.size(); ++index) {
            if (index > 0) {
                ranked << ",";
            }
            ranked << top[index].color << ":" << top[index].count;
        }
        topText = ranked.str();
    }
    ostringstream out;
    out << "STATS W=" << registry.board.width << " H=" << registry.board.height
        << " GAMES=" << registry.games << " ATTEMPTS=" << registry.attempts
        << " VALID=" << registry.valid << " INVALID=" << registry.invalid
        << " UNDOS=" << registry.undos << " SCORE=" << registry.score
        << " CLEARED=" << registry.cleared << " MOVES=" << registry.movesLeft
        << " TARGET=" << registry.target << " MAX_CHAIN=" << registry.maxChain
        << " PROGRESS_BPS=" << progressBps(registry.cleared, registry.target)
        << " TOP=" << topText;
    return out.str();
}
