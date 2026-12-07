#include "app.hpp"

static std::string listLine(const std::vector<int> &ids) {
    if (ids.empty()) {
        return "LIST 0";
    }
    std::string line = "LIST " + std::to_string(ids.size()) + " ";
    for (std::size_t index = 0; index < ids.size(); ++index) {
        if (index > 0) {
            line += " ";
        }
        line += std::to_string(ids[index]);
    }
    return line;
}

std::string queryId(const GameState &state, int pid) {
    if (!validId(state, pid)) {
        return "ERR ID";
    }
    const Province &province = state.provinces[static_cast<std::size_t>(pid - 1)];
    std::ostringstream output;
    output << "PROV " << province.pid << " " << province.owner << " "
           << TERRAIN_NAMES[province.terrain] << " " << province.garrison
           << " " << province.fort << " " << province.value << " "
           << provinceScore(province);
    return output.str();
}

std::string dispatchQuery(const GameState &state,
                          const std::vector<std::string> &args) {
    if (state.n <= 0) {
        return "ERR STATE";
    }
    if (args.size() != 2) {
        return "ERR SYNTAX";
    }
    std::string mode = upperCopy(args[0]);
    if (mode == "ID") {
        int pid = 0;
        if (!parseUint(args[1], pid)) {
            return "ERR ARG";
        }
        return queryId(state, pid);
    }
    if (mode == "OWNER") {
        char owner = ownerName(args[1]);
        if (owner == '\0') {
            return "ERR ARG";
        }
        std::vector<int> ids;
        for (const Province &province : state.provinces) {
            if (province.owner == owner) {
                ids.push_back(province.pid);
            }
        }
        return listLine(ids);
    }
    if (mode == "TERRAIN") {
        int terrain = terrainIndex(args[1]);
        if (terrain < 0) {
            return "ERR ARG";
        }
        std::vector<int> ids;
        for (const Province &province : state.provinces) {
            if (province.terrain == terrain) {
                ids.push_back(province.pid);
            }
        }
        return listLine(ids);
    }
    return "ERR SYNTAX";
}
