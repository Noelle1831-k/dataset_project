#include "app.hpp"

namespace dungeon {

int lower_median(std::vector<int> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    int index = static_cast<int>(values.size() - 1) / 2;
    return values[index];
}

std::string stats_line(State &state) {
    std::vector<std::string> ids = all_ids(state);
    int total_gold = 0;
    int total_ehp = 0;
    int total_score = 0;
    int cleared = 0;
    int hidden = 0;
    int keys_left = 0;
    int max_depth = 0;
    int best_score = 0;
    int count = static_cast<int>(ids.size());
    std::string best_id = "-";
    bool first = true;
    std::vector<int> depths;
    for (int i = 0; i < count; i++) {
        Room &room = state.rooms[ids[i]];
        int value = score_room(room);
        total_gold += room.gold;
        total_ehp += room.ehp;
        total_score += value;
        keys_left += room.key;
        depths.push_back(room.depth);
        if (room.cleared != 0) {
            cleared += 1;
        }
        if (room.hidden != 0) {
            hidden += 1;
        }
        if (room.depth > max_depth) {
            max_depth = room.depth;
        }
        if (first || value > best_score || (value == best_score && room.id < best_id)) {
            best_id = room.id;
            best_score = value;
            first = false;
        }
    }
    int avg_ehp = count > 0 ? total_ehp / count : 0;
    int med_depth = lower_median(depths);
    std::string line = "STATS rooms=" + std::to_string(count);
    line += " cleared=" + std::to_string(cleared);
    line += " hidden=" + std::to_string(hidden);
    line += " keysleft=" + std::to_string(keys_left);
    line += " goldleft=" + std::to_string(total_gold);
    line += " ehpsum=" + std::to_string(total_ehp);
    line += " avgehp=" + std::to_string(avg_ehp);
    line += " maxdepth=" + std::to_string(max_depth);
    line += " meddepth=" + std::to_string(med_depth);
    line += " best=" + best_id + ":" + std::to_string(best_score);
    line += " total=" + std::to_string(total_score);
    line += " herogold=" + std::to_string(state.hero.gold);
    return line;
}

}
