#include "app.hpp"

static std::string formatLabel(const Asset &asset) {
    if (asset.exports == 0) {
        return "none";
    }
    return asset.last_format;
}

static std::string queryRank(const State &state, const std::vector<std::string> &tokens) {
    bool ok = false;
    int count = parseUint(tokens[2], 1, 12, ok);
    if (!ok) {
        return "ERR RANGE";
    }
    std::string wanted = "";
    bool hasWanted = false;
    if (tokens.size() == 4) {
        wanted = parseFormat(tokens[3]);
        if (wanted.empty()) {
            return "ERR FORMAT";
        }
        hasWanted = true;
    }
    std::vector<const Asset *> rows = topAssets(state, count, wanted, hasWanted);
    std::string output;
    int position = 1;
    for (const Asset *asset : rows) {
        output += "RANK " + std::to_string(position) + " " + asset->id + " "
            + std::to_string(assetScore(*asset)) + " "
            + std::to_string(asset->width * asset->height) + " "
            + formatLabel(*asset) + "\n";
        position += 1;
    }
    output += "END " + std::to_string(rows.size());
    return output;
}

static std::string queryList(const State &state, const std::vector<std::string> &tokens) {
    std::string wanted = "";
    bool hasWanted = false;
    if (tokens.size() == 3) {
        wanted = parseFormat(tokens[2]);
        if (wanted.empty()) {
            return "ERR FORMAT";
        }
        hasWanted = true;
    }
    std::vector<const Asset *> picked;
    for (const Asset &asset : state.assets) {
        if (!hasWanted || (asset.exports > 0 && asset.last_format == wanted)) {
            picked.push_back(&asset);
        }
    }
    std::vector<const Asset *> rows = orderAssets(picked);
    std::string output = "LIST " + std::to_string(rows.size()) + "\n";
    for (const Asset *asset : rows) {
        output += "ITEM " + asset->id + " " + std::to_string(asset->width) + " "
            + std::to_string(asset->height) + " " + std::to_string(asset->layers.size())
            + " " + formatLabel(*asset) + "\n";
    }
    output += "END " + std::to_string(rows.size());
    return output;
}

std::string runQuery(const State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() < 2) {
        return "ERR SYNTAX";
    }
    if (tokens[1] == "stats") {
        if (tokens.size() != 2) {
            return "ERR SYNTAX";
        }
        return statsReport(state);
    }
    if (tokens[1] == "rank") {
        if (tokens.size() < 3 || tokens.size() > 4) {
            return "ERR SYNTAX";
        }
        return queryRank(state, tokens);
    }
    if (tokens[1] == "list") {
        if (tokens.size() > 3) {
            return "ERR SYNTAX";
        }
        return queryList(state, tokens);
    }
    return "ERR SYNTAX";
}
