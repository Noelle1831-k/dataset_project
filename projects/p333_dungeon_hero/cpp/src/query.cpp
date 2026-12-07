#include "app.hpp"

namespace dungeon {

std::string format_room(const Room &room) {
    std::string joined = "-";
    for (size_t i = 0; i < room.links.size(); i++) {
        if (i == 0) {
            joined = room.links[i];
        } else {
            joined += "," + room.links[i];
        }
    }
    std::string line = "ROOM " + room.id + " depth=" + std::to_string(room.depth);
    line += " ehp=" + std::to_string(room.ehp) + "/" + std::to_string(room.emax);
    line += " eatk=" + std::to_string(room.eatk);
    line += " gold=" + std::to_string(room.gold);
    line += " key=" + std::to_string(room.key);
    line += " hidden=" + std::to_string(room.hidden);
    line += " cleared=" + std::to_string(room.cleared);
    line += " links=" + std::to_string(room.links.size()) + ":" + joined;
    return line;
}

std::string state_line(const State &state) {
    const Hero &hero = state.hero;
    std::string line = "STATE hp=" + std::to_string(hero.hp) + "/" + std::to_string(hero.maxhp);
    line += " atk=" + std::to_string(hero.atk);
    line += " def=" + std::to_string(hero.def);
    line += " gold=" + std::to_string(hero.gold);
    line += " keys=" + std::to_string(hero.keys);
    line += " potions=" + std::to_string(hero.potions);
    line += " room=" + hero.room;
    line += " alive=" + std::to_string(hero.alive);
    line += " undoable=" + std::to_string(state.history.size());
    return line;
}

std::string run_query(State &state, const std::vector<std::string> &args) {
    if (!state.has_hero) {
        return fail("NO_INIT");
    }
    if (args.empty()) {
        return state_line(state);
    }
    std::string head = upper_text(args[0]);
    if (head == "STATE" && args.size() == 1) {
        return state_line(state);
    }
    if (head == "ALL" && args.size() == 1) {
        std::vector<std::string> ids = all_ids(state);
        std::string out = "OK QUERY ALL n=" + std::to_string(ids.size()) + "\n";
        for (size_t i = 0; i < ids.size(); i++) {
            out += format_room(state.rooms[ids[i]]) + "\n";
        }
        out.pop_back();
        return out;
    }
    if (head == "STATS" && args.size() == 1) {
        return stats_line(state);
    }
    if (head == "TOP") {
        if (args.size() != 2) {
            return fail("BAD_CMD");
        }
        int limit = 0;
        if (!in_range(args[1], 1, 1000, limit)) {
            return fail("BAD_ARG");
        }
        return top_line(state, limit);
    }
    if (args.size() != 1) {
        return fail("BAD_CMD");
    }
    if (!valid_id(args[0])) {
        return fail("BAD_ARG");
    }
    Room *room = find_room(state, args[0]);
    if (room == nullptr) {
        return fail("ROOM_NOT_FOUND");
    }
    return format_room(*room);
}

}
