#include "common.hpp"

using namespace std;

namespace engine {

OperationEngine::OperationEngine(Registry& registry, JournalLog& journal)
    : registry_(registry), journal_(journal) {}

Status OperationEngine::resolveMosaic(const string& mid, Mosaic*& out) const {
    out = registry_.mosaic(mid);
    return out == nullptr ? Status::NotFound : Status::Ok;
}

vector<string> OperationEngine::registerTile(
    const vector<string>& tokens) const {
    if (tokens.size() != 6) {
        return {"ERR SYNTAX"};
    }
    const string& tid = tokens[1];
    if (!isIdent(tid)) {
        return {"ERR ARG"};
    }
    TileSpec spec;
    const vector<string> args(tokens.begin() + 2, tokens.end());
    if (!decodeTileArgs(args, spec)) {
        return {"ERR ARG"};
    }
    registry_.putTile(tid, spec.r, spec.g, spec.b, spec.stock);
    ostringstream out;
    out << "OK TILE tid=" << tid << " r=" << spec.r << " g=" << spec.g
        << " b=" << spec.b << " stock=" << spec.stock;
    return {out.str()};
}

vector<string> OperationEngine::createMosaic(
    const vector<string>& tokens) {
    if (tokens.size() != 5) {
        return {"ERR SYNTAX"};
    }
    const string& mid = tokens[1];
    if (!isIdent(mid)) {
        return {"ERR ARG"};
    }
    GridSpec grid;
    const vector<string> gridArgs(tokens.begin() + 2, tokens.begin() + 4);
    if (!decodeGridArgs(gridArgs, grid)) {
        return {"ERR ARG"};
    }
    int mode = 0;
    if (!decodeMode(tokens[4], mode)) {
        return {"ERR ARG"};
    }
    if (registry_.mosaic(mid) != nullptr) {
        return {"ERR EXISTS"};
    }
    Mosaic& mosaic = registry_.addMosaic(mid, grid.cols, grid.rows, mode);
    ostringstream out;
    out << "OK MOSAIC mid=" << mid << " cells=" << mosaic.count()
        << " mode=" << tokens[4];
    return {out.str()};
}

vector<string> OperationEngine::placeTile(
    const vector<string>& tokens) {
    if (tokens.size() != 4) {
        return {"ERR SYNTAX"};
    }
    const string& mid = tokens[1];
    const string& tid = tokens[3];
    if (!isIdent(mid) || !isIdent(tid)) {
        return {"ERR ARG"};
    }
    i64 cell = 0;
    if (!decodeUint(tokens[2], cell)) {
        return {"ERR ARG"};
    }
    Mosaic* mosaic = nullptr;
    if (resolveMosaic(mid, mosaic) != Status::Ok) {
        return {"ERR NO_MOSAIC"};
    }
    if (cell >= static_cast<i64>(mosaic->count())) {
        return {"ERR NO_CELL"};
    }
    Tile* tile = registry_.tile(tid);
    if (tile == nullptr) {
        return {"ERR NO_TILE"};
    }
    if (tile->stock <= 0) {
        return {"ERR NO_STOCK"};
    }
    const size_t slot = static_cast<size_t>(cell);
    const string prev = mosaic->cells[slot];
    if (!prev.empty()) {
        registry_.tile(prev)->stock += 1;
    }
    tile->stock -= 1;
    mosaic->cells[slot] = tid;
    journal_.record(mid, static_cast<int>(cell), prev, tid);
    ostringstream out;
    out << "OK PLACE mid=" << mid << " cell=" << cell << " tid=" << tid
        << " stock_left=" << tile->stock;
    return {out.str()};
}

vector<string> OperationEngine::clearCell(
    const vector<string>& tokens) {
    if (tokens.size() != 3) {
        return {"ERR SYNTAX"};
    }
    const string& mid = tokens[1];
    if (!isIdent(mid)) {
        return {"ERR ARG"};
    }
    i64 cell = 0;
    if (!decodeUint(tokens[2], cell)) {
        return {"ERR ARG"};
    }
    Mosaic* mosaic = nullptr;
    if (resolveMosaic(mid, mosaic) != Status::Ok) {
        return {"ERR NO_MOSAIC"};
    }
    if (cell >= static_cast<i64>(mosaic->count())) {
        return {"ERR NO_CELL"};
    }
    const size_t slot = static_cast<size_t>(cell);
    const string prev = mosaic->cells[slot];
    if (prev.empty()) {
        return {"ERR EMPTY"};
    }
    registry_.tile(prev)->stock += 1;
    mosaic->cells[slot] = "";
    journal_.record(mid, static_cast<int>(cell), prev, "");
    ostringstream out;
    out << "OK CLEAR mid=" << mid << " cell=" << cell;
    return {out.str()};
}

vector<string> OperationEngine::rollback(const vector<string>& tokens) {
    if (tokens.size() != 3) {
        return {"ERR SYNTAX"};
    }
    const string& mid = tokens[1];
    if (!isIdent(mid)) {
        return {"ERR ARG"};
    }
    i64 k = 0;
    const vector<string> args(tokens.begin() + 1, tokens.end());
    if (!decodeRollback(args, k)) {
        return {"ERR ARG"};
    }
    Mosaic* mosaic = nullptr;
    if (resolveMosaic(mid, mosaic) != Status::Ok) {
        return {"ERR NO_MOSAIC"};
    }
    if (journal_.depth(mid) == 0U) {
        return {"ERR EMPTY"};
    }
    const int reverted = journal_.rollback(registry_, mid, k);
    ostringstream out;
    out << "OK ROLLBACK mid=" << mid << " reverted=" << reverted
        << " filled=" << registry_.filledCount(*mosaic);
    return {out.str()};
}

}  // namespace engine
