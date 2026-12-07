#include "app.hpp"

std::vector<RankRow> buildRanking(const Canvas &canvas, int limit) {
    std::map<int, int> areas = tileAreas(canvas);
    int total = coveredTotal(canvas);
    std::vector<RankRow> rows;
    for (std::size_t index = 0; index < canvas.tiles.size(); index += 1) {
        int slot = static_cast<int>(index) + 1;
        std::map<int, int>::iterator found = areas.find(slot);
        int area = found == areas.end() ? 0 : found->second;
        if (area <= 0) {
            continue;
        }
        const Tile &tile = canvas.tiles[index];
        int share = total > 0 ? (10000 * area) / total : 0;
        rows.push_back(RankRow{tile.id, area, tile.focus, share});
    }
    std::sort(rows.begin(), rows.end(), [](const RankRow &left, const RankRow &right) {
        if (left.area != right.area) {
            return left.area > right.area;
        }
        if (left.focus != right.focus) {
            return left.focus > right.focus;
        }
        return left.id < right.id;
    });
    if (static_cast<int>(rows.size()) > limit) {
        rows.resize(static_cast<std::size_t>(limit));
    }
    return rows;
}

std::vector<std::string> commandRank(Engine &state, const std::vector<std::string> &args) {
    if (!state.hasCanvas()) {
        return {"ERR NO_CANVAS"};
    }
    if (args.size() != 1) {
        return {"ERR SYNTAX"};
    }
    IntResult limit = parseInteger(args[0], 1, 512);
    if (!limit.ok) {
        return {"ERR " + limit.error};
    }
    std::vector<RankRow> rows = buildRanking(state.getCanvas(), limit.value);
    std::vector<std::string> output;
    output.push_back("OK RANK " + std::to_string(rows.size()));
    for (std::size_t index = 0; index < rows.size(); index += 1) {
        const RankRow &row = rows[index];
        output.push_back("R" + std::to_string(index + 1) + " " + row.id + " " +
            std::to_string(row.area) + " " + std::to_string(row.focus) + " " + std::to_string(row.share));
    }
    return output;
}
