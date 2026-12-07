#include "app.hpp"

std::string formatState(const Survivor &s) {
    return "STATE " + s.sid + " " + s.charName + " " + std::to_string(s.zone) +
        " " + std::to_string(s.hp) + " " + std::to_string(s.maxHp) + " " +
        std::to_string(s.stam) + " " + std::to_string(s.maxStam) + " " +
        std::to_string(s.supply) + " " + std::to_string(s.score) + " " +
        s.status();
}

std::string cmdState(World &world, const std::vector<std::string> &tokens) {
    requireTokens(tokens, 2);
    std::string sid = parseId(tokens[1]);
    Survivor *s = world.find(sid);
    return formatState(*s);
}

bool matches(const Survivor &s, int zone, int minimum) {
    if (s.zone != zone) {
        return false;
    }
    if (s.score < minimum) {
        return false;
    }
    return true;
}

std::vector<const Survivor *> scanZone(const World &world, int zone, int minimum) {
    std::vector<const Survivor *> found;
    for (std::size_t i = 0; i < world.survivors.size(); ++i) {
        if (matches(world.survivors[i], zone, minimum)) {
            found.push_back(&world.survivors[i]);
        }
    }
    std::sort(found.begin(), found.end(),
        [](const Survivor *a, const Survivor *b) {
            if (a->score != b->score) {
                return a->score > b->score;
            }
            return a->sid < b->sid;
        });
    return found;
}

std::string cmdQuery(World &world, const std::vector<std::string> &tokens) {
    requireTokens(tokens, 3);
    int zone = parseZone(tokens[1]);
    int minimum = parseInteger(tokens[2]);
    std::vector<const Survivor *> rows = scanZone(world, zone, minimum);
    std::string out = "QUERY " + std::to_string(rows.size());
    for (std::size_t i = 0; i < rows.size(); ++i) {
        const Survivor *s = rows[i];
        out += "\nQ " + s->sid + " " + std::to_string(s->zone) + " " +
            std::to_string(s->hp) + " " + std::to_string(s->score);
    }
    return out;
}
