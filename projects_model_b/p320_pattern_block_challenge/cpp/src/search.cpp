#include "common.hpp"
using namespace std;
using namespace engine;
namespace engine {

static const vector<string> KIND_NAMES = {"tri", "rhom", "trap", "hex"};
static const vector<string> SORT_NAMES = {"id", "area", "kind", "pos"};
static const vector<string> STATUS_NAMES = {"placed", "removed", "all"};

ReportQuery parseReport(const Args& args) {
    ReportQuery query;
    query.kind = textOr(args, "kind", "all");
    if (query.kind != "all" && !kindExists(query.kind)) throw LexError("TYPE");
    query.status = enumOr(args, "status", STATUS_NAMES, "all");
    query.sort = enumOr(args, "sort", SORT_NAMES, "id");
    query.limit = needIntDefault(args, "limit", 0);
    query.hint = needIntDefault(args, "hint", 0);
    if (query.limit < 0 || query.limit > 1000 || query.hint < 0 || query.hint > 1) {
        throw LexError("BOUNDS");
    }
    return query;
}

vector<Block> filterBlocks(const Game& game, const ReportQuery& query) {
    vector<Block> rows;
    for (const auto& block : game.registry.all()) {
        if (query.kind != "all" && block.kind != query.kind) continue;
        if (query.status != "all" && block.status != query.status) continue;
        rows.push_back(block);
    }
    return rows;
}

vector<Block> sortBlocks(vector<Block> blocks, const string& mode) {
    sort(blocks.begin(), blocks.end(), [&mode](const Block& left, const Block& right) {
        if (mode == "area" && left.area != right.area) return left.area > right.area;
        if (mode == "kind" && left.kind != right.kind) return left.kind < right.kind;
        if (mode == "pos" && left.row != right.row) return left.row < right.row;
        if (mode == "pos" && left.col != right.col) return left.col < right.col;
        return left.id < right.id;
    });
    return blocks;
}

QueryResult queryReport(const Game& game, const Args& args) {
    ReportQuery options = parseReport(args);
    QueryResult result;
    result.rows = sortBlocks(filterBlocks(game, options), options.sort);
    if (options.limit > 0 && static_cast<int>(result.rows.size()) > options.limit) {
        result.rows.resize(static_cast<size_t>(options.limit));
    }
    result.hint = options.hint;
    result.empty = firstEmpty(game.rows, game.cols, game.registry.occupied());
    return result;
}

} // namespace engine
