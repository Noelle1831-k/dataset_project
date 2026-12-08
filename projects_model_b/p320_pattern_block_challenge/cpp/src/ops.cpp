#include "common.hpp"
using namespace std;
using namespace engine;
namespace engine {

static void ensureInit(const Game& game) {
    if (!game.initialized) throw LexError("NO_INIT");
}

static string frame(const string& head, int coverage, int target) {
    ostringstream out;
    out << head << " coverage=" << coverage << " target=" << target;
    return out.str();
}

string actionInit(Game& game, const Args& args) {
    int level = needInt(args, "level");
    if (level < 1 || level > 18) throw LexError("BOUNDS");
    game.level = level;
    game.rows = levelRows(level);
    game.cols = levelCols(level);
    game.initialized = true;
    game.registry.clear();
    game.journal.clear();
    ostringstream out;
    out << "OK INIT level=" << level << " rows=" << game.rows << " cols=" << game.cols
        << " target=" << game.rows * game.cols << " blocks=0 coverage=0";
    return out.str();
}

string actionPlace(Game& game, const Args& args) {
    ensureInit(game);
    int id = needInt(args, "id");
    vector<string> kinds = {"tri", "rhom", "trap", "hex"};
    string kind = needEnum(args, "kind", kinds);
    int rot = needInt(args, "rot");
    int row = needInt(args, "row");
    int col = needInt(args, "col");
    if (id < 1 || id > 99999 || rot < 0 || rot > 3) throw LexError("BOUNDS");
    if (row < 0 || col < 0 || row > 99 || col > 99) throw LexError("BOUNDS");
    if (game.registry.has(id)) throw LexError("DUP");
    auto cells = footprint(kind, rot, row, col);
    if (!isFit(cells, game.rows, game.cols)) throw LexError("BOUNDS");
    auto occupied = game.registry.occupied();
    for (const auto& cell : cells) if (occupied.count(cell)) throw LexError("OCCUPIED");
    game.journal.push(capture(game));
    Block block = makeBlock(id, kind, rot, row, col);
    game.registry.add(block);
    ostringstream out;
    out << "OK PLACE id=" << id << " kind=" << kind << " rot=" << rot << " row=" << row
        << " col=" << col << " area=" << block.area;
    return frame(out.str(), game.registry.coverage(), game.rows * game.cols);
}

string actionMove(Game& game, const Args& args) {
    ensureInit(game);
    int id = needInt(args, "id");
    int row = needInt(args, "row");
    int col = needInt(args, "col");
    Block* block = game.registry.find(id);
    if (block == nullptr || block->status != "placed") throw LexError("NOT_FOUND");
    int rot = args.has("rot") ? needInt(args, "rot") : block->rot;
    if (rot < 0 || rot > 3 || row < 0 || col < 0 || row > 99 || col > 99) throw LexError("BOUNDS");
    auto cells = footprint(block->kind, rot, row, col);
    if (!isFit(cells, game.rows, game.cols)) throw LexError("BOUNDS");
    auto occupied = game.registry.occupied(id);
    for (const auto& cell : cells) if (occupied.count(cell)) throw LexError("OCCUPIED");
    game.journal.push(capture(game));
    block->rot = rot;
    block->row = row;
    block->col = col;
    ostringstream out;
    out << "OK MOVE id=" << id << " kind=" << block->kind << " rot=" << rot << " row=" << row
        << " col=" << col;
    return frame(out.str(), game.registry.coverage(), game.rows * game.cols);
}

string actionRemove(Game& game, const Args& args) {
    ensureInit(game);
    int id = needInt(args, "id");
    Block* block = game.registry.find(id);
    if (block == nullptr || block->status != "placed") throw LexError("NOT_FOUND");
    game.journal.push(capture(game));
    block->status = "removed";
    return frame("OK REMOVE id=" + to_string(id) + " status=removed",
                 game.registry.coverage(), game.rows * game.cols);
}

} // namespace engine
