#include "app.hpp"

namespace tp {

std::vector<std::string> cmdList(Store &store, const std::vector<std::string> &args) {
    std::vector<std::string> out;
    std::string field;
    std::string value;
    bool filtered = false;
    if (args.size() == 2) {
        filtered = true;
        field = args[0];
        value = args[1];
        if (field != "MODE" && field != "FROM" && field != "TO") {
            out.push_back("ERR ARGS");
            return out;
        }
        if (field == "MODE") {
            std::string mode;
            if (!parseMode(value, mode)) {
                out.push_back("ERR SYNTAX");
                return out;
            }
            value = mode;
        } else if (!validName(value)) {
            out.push_back("ERR SYNTAX");
            return out;
        }
    } else if (!args.empty()) {
        out.push_back("ERR ARGS");
        return out;
    }

    std::vector<Leg> legs = allSorted(store);
    std::vector<Leg> selected;
    for (size_t i = 0; i < legs.size(); i += 1) {
        const Leg &leg = legs[i];
        if (filtered && field == "MODE" && leg.mode != value) {
            continue;
        }
        if (filtered && field == "FROM" && leg.src != value) {
            continue;
        }
        if (filtered && field == "TO" && leg.dst != value) {
            continue;
        }
        selected.push_back(leg);
    }

    out.push_back("OK " + std::to_string(selected.size()));
    for (size_t i = 0; i < selected.size(); i += 1) {
        const Leg &leg = selected[i];
        out.push_back(leg.id + " " + leg.src + " " + leg.dst + " " + leg.mode + " " +
                      std::to_string(leg.dist) + " " + std::to_string(leg.cost) + " " +
                      std::to_string(leg.mins) + " " + std::to_string(leg.traffic));
    }
    return out;
}

}  // namespace tp
