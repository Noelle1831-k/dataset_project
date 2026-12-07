#include "app.hpp"

struct RankRow {
    long long area;
    int id;
    long long outerWidth;
    long long outerHeight;
};

std::string top(Store &store, const std::vector<std::string> &tokens) {
    if (!store.hasCanvas()) {
        return "ERR NO_CANVAS";
    }
    if (tokens.size() != 2 && tokens.size() != 3) {
        return "ERR ARG";
    }
    long long limit = 0;
    if (!parseInteger(tokens[1], limit)) {
        return "ERR ARG";
    }
    if (limit < 0 || limit > 256) {
        return "ERR RANGE";
    }
    long long minimum = 0;
    if (tokens.size() == 3) {
        if (!parseInteger(tokens[2], minimum)) {
            return "ERR ARG";
        }
        if (minimum < 0 || minimum > 1000000000) {
            return "ERR RANGE";
        }
    }
    std::vector<RankRow> rows;
    std::vector<Tile> tiles = store.allTiles();
    for (std::size_t index = 0; index < tiles.size(); index += 1) {
        long long area = tileArea(tiles[index]);
        if (area < minimum) {
            continue;
        }
        RankRow row;
        row.area = area;
        row.id = tiles[index].id;
        effectiveSize(tiles[index], row.outerWidth, row.outerHeight);
        rows.push_back(row);
    }
    std::sort(rows.begin(), rows.end(), [](const RankRow &a, const RankRow &b) {
        if (a.area != b.area) {
            return a.area > b.area;
        }
        return a.id < b.id;
    });
    std::size_t visible = rows.size();
    if (static_cast<long long>(visible) > limit) {
        visible = static_cast<std::size_t>(limit);
    }
    std::string output = "TOP " + std::to_string(visible);
    for (std::size_t index = 0; index < visible; index += 1) {
        output += "\nRANK " + std::to_string(index + 1) + " " +
                  std::to_string(rows[index].id) + " " +
                  std::to_string(rows[index].area) + " " +
                  std::to_string(rows[index].outerWidth) + " " +
                  std::to_string(rows[index].outerHeight);
    }
    return output;
}
