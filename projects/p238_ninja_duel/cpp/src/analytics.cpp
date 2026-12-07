#include "app.hpp"

namespace duel {

int int_mean(int total, int count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

std::string handle_stats(const Store &st, const History &hist) {
    int hp_sum = 0;
    int stam_sum = 0;
    int atk_sum = 0;
    int alive = 0;
    for (std::map<std::string, Ninja>::const_iterator it = st.ninjas.begin();
         it != st.ninjas.end(); ++it) {
        const Ninja &ninja = it->second;
        hp_sum += ninja.hp;
        stam_sum += ninja.stamina;
        atk_sum += ninja.atk;
        if (ninja.hp > 0) {
            alive += 1;
        }
    }
    int count = count_ninjas(st);
    int avg_hp = int_mean(hp_sum, count);
    std::string line = "STATS ninjas=" + std::to_string(count);
    line += " alive=" + std::to_string(alive);
    line += " hp_sum=" + std::to_string(hp_sum);
    line += " stam_sum=" + std::to_string(stam_sum);
    line += " atk_sum=" + std::to_string(atk_sum);
    line += " duels=" + std::to_string(st.duels);
    line += " history=" + std::to_string(history_depth(hist));
    line += " strikes=" + std::to_string(st.strikes);
    line += " dmg_sum=" + std::to_string(st.dmg_sum);
    line += " avg_hp=" + std::to_string(avg_hp);
    return line;
}

}
