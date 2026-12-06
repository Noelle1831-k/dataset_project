#include "app.hpp"

namespace {

std::string upper(const std::string &text) {
    std::string result = text;
    for (char &ch : result) {
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - 32);
        }
    }
    return result;
}

bool is_error(const std::string &text) {
    return text.size() >= 3 && text.compare(0, 3, "ERR") == 0;
}

std::string mutate(Store &store, History &state, std::string (*action)(Store &, const std::string &, const std::string &, ll),
                   const std::string &id, const std::string &kind, ll amount) {
    Snapshot snap = store.capture();
    std::string result = action(store, id, kind, amount);
    if (!is_error(result)) {
        state.push(snap);
    }
    return result;
}

std::string handle_add(Store &store, History &state, const std::vector<std::string> &args) {
    if (args.size() != 7) {
        return "ERR SYNTAX";
    }
    std::string terrain = parser::parse_enum(args[2], {"PLAIN", "FOREST", "HILL", "SWAMP", "MOUNTAIN"});
    if (terrain.empty() || !terrain_valid(terrain) || !parser::valid_name(args[0]) ||
        !parser::valid_name(args[1])) {
        return "ERR ARG";
    }
    ll values[4] = {0, 0, 0, 0};
    for (int index = 0; index < 4; index += 1) {
        if (!parser::parse_int(args[3 + static_cast<std::size_t>(index)], &values[index])) {
            return "ERR ARG";
        }
    }
    Snapshot snap = store.capture();
    std::string result = mutations::add_kingdom(store, args[0], args[1], terrain, values[0], values[1],
                                                values[2], values[3]);
    if (!is_error(result)) {
        state.push(snap);
    }
    return result;
}

std::string handle_build(Store &store, History &state, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR SYNTAX";
    }
    std::string kind = parser::parse_enum(args[1], {"FARM", "MINE", "MILL", "BARRACKS"});
    ll count = 0;
    bool ok = parser::parse_int(args[2], &count);
    if (kind.empty() || !building_kind(kind) || !ok) {
        return "ERR ARG";
    }
    return mutate(store, state, mutations::build, args[0], kind, count);
}

std::string handle_train(Store &store, History &state, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR SYNTAX";
    }
    std::string unit = parser::parse_enum(args[1], {"INF", "ARCH", "CAV"});
    ll units = 0;
    bool ok = parser::parse_int(args[2], &units);
    if (unit.empty() || !unit_kind(unit) || !ok) {
        return "ERR ARG";
    }
    return mutate(store, state, mutations::train, args[0], unit, units);
}

std::string handle_battle(Store &store, History &state, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR SYNTAX";
    }
    ll units = 0;
    if (!parser::parse_int(args[2], &units)) {
        return "ERR ARG";
    }
    Snapshot snap = store.capture();
    std::string result = mutations::battle(store, args[0], args[1], units);
    if (!is_error(result)) {
        state.push(snap);
    }
    return result;
}

std::string handle_tick(Store &store, History &state, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR SYNTAX";
    }
    ll turns = 0;
    if (!parser::parse_int(args[0], &turns) || turns < 1 || turns > 99) {
        return "ERR ARG";
    }
    Snapshot snap = store.capture();
    std::string result = mutations::tick(store, turns);
    if (!is_error(result)) {
        state.push(snap);
    }
    return result;
}

std::string execute(Store &store, History &state, const std::vector<std::string> &parts) {
    std::string command = upper(parts[0]);
    std::vector<std::string> args(parts.begin() + 1, parts.end());
    if (command == "ADD") {
        return handle_add(store, state, args);
    }
    if (command == "BUILD") {
        return handle_build(store, state, args);
    }
    if (command == "TRAIN") {
        return handle_train(store, state, args);
    }
    if (command == "BATTLE") {
        return handle_battle(store, state, args);
    }
    if (command == "TICK") {
        return handle_tick(store, state, args);
    }
    if (command == "UNDO") {
        if (args.size() > 1) {
            return "ERR SYNTAX";
        }
        ll steps = 1;
        if (args.size() == 1 && !parser::parse_int(args[0], &steps)) {
            return "ERR ARG";
        }
        return state.undo(store, steps);
    }
    if (command == "STATE") {
        if (args.size() > 1) {
            return "ERR SYNTAX";
        }
        bool with_id = args.size() == 1;
        return query::state(store, with_id ? args[0] : std::string(), with_id);
    }
    if (command == "RANK") {
        if (args.size() != 1) {
            return "ERR SYNTAX";
        }
        ll limit = 0;
        if (!parser::parse_int(args[0], &limit)) {
            return "ERR ARG";
        }
        return ranking::rank(store, limit);
    }
    if (command == "STATS") {
        if (!args.empty()) {
            return "ERR SYNTAX";
        }
        return analytics::stats(store, static_cast<ll>(state.depth()), state.total());
    }
    return "ERR SYNTAX";
}

}  // namespace

int main(void) {
    Store store;
    History state;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> parts = parser::tokenize(line);
        if (parts.empty()) {
            continue;
        }
        if (upper(parts[0]) == "QUIT") {
            break;
        }
        std::cout << execute(store, state, parts) << "\n";
    }
    return 0;
}
