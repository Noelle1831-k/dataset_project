#include "app.hpp"

namespace dungeon {

int score_room(const Room &room) {
    return room.gold * 3 + room.depth * 2 + room.key * 5 - room.ehp;
}

std::vector<std::pair<std::string, int> > ranked_ids(State &state) {
    std::vector<std::pair<std::string, int> > rows;
    for (auto it = state.rooms.begin(); it != state.rooms.end(); ++it) {
        rows.push_back(std::make_pair(it->first, score_room(it->second)));
    }
    std::sort(rows.begin(), rows.end(), [](const std::pair<std::string, int> &left,
                                          const std::pair<std::string, int> &right) {
        if (left.second != right.second) {
            return left.second > right.second;
        }
        return left.first < right.first;
    });
    return rows;
}

std::string top_line(State &state, int limit) {
    std::vector<std::pair<std::string, int> > rows = ranked_ids(state);
    int count = static_cast<int>(rows.size());
    if (limit < count) {
        count = limit;
    }
    if (count == 0) {
        return "TOP n=0 -";
    }
    std::string line = "TOP n=" + std::to_string(count);
    for (int i = 0; i < count; i++) {
        line += " " + rows[i].first + ":" + std::to_string(rows[i].second);
    }
    return line;
}

}
