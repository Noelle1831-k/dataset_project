#include "app.hpp"

#include <sstream>

static std::string format_cars(const Store &store) {
    std::vector<Car> entries = cars_sorted(store);
    if (entries.empty()) {
        return "CARS 0";
    }
    std::ostringstream os;
    os << "CARS " << entries.size();
    for (std::size_t i = 0; i < entries.size(); i += 1) {
        os << " " << entries[i].cid << ":" << entries[i].speed << ":"
           << entries[i].handling;
    }
    return os.str();
}

static std::string format_tracks(const Store &store) {
    std::vector<Track> entries = tracks_sorted(store);
    if (entries.empty()) {
        return "TRACKS 0";
    }
    std::ostringstream os;
    os << "TRACKS " << entries.size();
    for (std::size_t i = 0; i < entries.size(); i += 1) {
        os << " " << entries[i].tid << ":" << entries[i].length << ":"
           << entries[i].grip;
    }
    return os.str();
}

std::string format_race(const Race &race) {
    std::ostringstream os;
    os << "RACE " << race.rid << " " << race.tick << " " << race.track << " "
       << race.cars.size();
    for (std::size_t i = 0; i < race.cars.size(); i += 1) {
        const RaceCar &rc = race.cars[i];
        os << " " << rc.cid << ":" << rc.progress << ":" << rc.damage << ":"
           << (rc.finished ? 1 : 0);
    }
    return os.str();
}

std::string format_best(const Race &race, int k) {
    std::vector<const RaceCar *> board = top_k(race, k);
    std::ostringstream os;
    os << "BEST " << board.size();
    for (std::size_t i = 0; i < board.size(); i += 1) {
        os << " " << board[i]->cid << ":" << board[i]->progress;
    }
    return os.str();
}

std::string query_handle(const Store &store, const std::vector<std::string> &tok) {
    if (tok.empty()) {
        return "ERR ARG";
    }
    std::string kind;
    for (std::size_t i = 0; i < tok[0].size(); i += 1) {
        char ch = tok[0][i];
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - 'a' + 'A');
        }
        kind.push_back(ch);
    }
    if (kind == "CARS") {
        if (tok.size() != 1) {
            return "ERR ARG";
        }
        return format_cars(store);
    }
    if (kind == "TRACKS") {
        if (tok.size() != 1) {
            return "ERR ARG";
        }
        return format_tracks(store);
    }
    if (kind == "RACE") {
        if (tok.size() != 2) {
            return "ERR ARG";
        }
        std::map<std::string, Race>::const_iterator it = store.races.find(tok[1]);
        if (it == store.races.end()) {
            return "ERR NOENT";
        }
        return format_race(it->second);
    }
    if (kind == "LEADER") {
        if (tok.size() != 2) {
            return "ERR ARG";
        }
        std::map<std::string, Race>::const_iterator it = store.races.find(tok[1]);
        if (it == store.races.end()) {
            return "ERR NOENT";
        }
        const RaceCar *leader = leader_of(it->second);
        if (leader == NULL) {
            return "ERR STATE";
        }
        std::ostringstream os;
        os << "LEADER " << leader->cid << " " << leader->progress;
        return os.str();
    }
    if (kind == "BEST") {
        if (tok.size() != 3) {
            return "ERR ARG";
        }
        std::map<std::string, Race>::const_iterator it = store.races.find(tok[1]);
        if (it == store.races.end()) {
            return "ERR NOENT";
        }
        ll k = 0;
        if (!int_parse(tok[2], k) || k < 1 || k > 8) {
            return "ERR ARG";
        }
        return format_best(it->second, static_cast<int>(k));
    }
    return "ERR ARG";
}
