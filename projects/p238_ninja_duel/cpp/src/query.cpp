#include "app.hpp"

namespace duel {

std::vector<const Ninja *> living_in_duel(const Store &st, int duel) {
    std::vector<const Ninja *> found;
    for (std::map<std::string, Ninja>::const_iterator it = st.ninjas.begin();
         it != st.ninjas.end(); ++it) {
        const Ninja &ninja = it->second;
        if (ninja.duel == duel && ninja.hp > 0) {
            found.push_back(&ninja);
        }
    }
    return found;
}

std::string handle_state(Store &st, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARGS";
    }
    Ninja *ninja = find_ninja(st, args[0]);
    if (ninja == NULL) {
        return "ERR NO_NINJA";
    }
    std::string line = "STATE " + ninja->nid + " d" + std::to_string(ninja->duel);
    line += " " + std::to_string(ninja->hp) + " " + std::to_string(ninja->stamina);
    line += " " + std::to_string(ninja->atk) + " " + std::string(stance_name(ninja->stance));
    line += " " + std::to_string(ninja->x) + " " + std::to_string(ninja->y);
    line += " " + std::to_string(ninja->seq);
    return line;
}

}
