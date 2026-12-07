#include "app.hpp"

std::vector<std::string> query_dispatch(Kingdom &k, const std::vector<std::string> &parts) {
    if (parts.size() == 2) {
        std::string topic = lower_token(parts[1]);
        if (topic == "res") {
            std::string line = "RES gold=" + std::to_string(k.gold);
            line += " food=" + std::to_string(k.food);
            line += " wood=" + std::to_string(k.wood);
            return std::vector<std::string>{line};
        }
        if (topic == "army") {
            std::string line = "ARMY infantry=" + std::to_string(k.infantry);
            line += " archer=" + std::to_string(k.archer);
            line += " cavalry=" + std::to_string(k.cavalry);
            line += " total=" + std::to_string(army_total(k));
            line += " power=" + std::to_string(combat_power(k));
            line += " cap=" + std::to_string(army_cap(k));
            line += " defense=" + std::to_string(wall_defense(k));
            return std::vector<std::string>{line};
        }
        if (topic == "build") {
            std::string line = "BUILD farm=" + std::to_string(k.farm);
            line += " mine=" + std::to_string(k.mine);
            line += " barracks=" + std::to_string(k.barracks);
            line += " wall=" + std::to_string(k.wall);
            return std::vector<std::string>{line};
        }
        if (topic == "state") {
            std::string line = "STATE gold=" + std::to_string(k.gold);
            line += " food=" + std::to_string(k.food);
            line += " wood=" + std::to_string(k.wood);
            line += " tick=" + std::to_string(k.tick);
            line += " farm=" + std::to_string(k.farm);
            line += " mine=" + std::to_string(k.mine);
            line += " barracks=" + std::to_string(k.barracks);
            line += " wall=" + std::to_string(k.wall);
            line += " infantry=" + std::to_string(k.infantry);
            line += " archer=" + std::to_string(k.archer);
            line += " cavalry=" + std::to_string(k.cavalry);
            line += " conquered=" + std::to_string(conquered_total(k));
            return std::vector<std::string>{line};
        }
        return std::vector<std::string>{"ERR ARG"};
    }
    if (parts.size() != 3) {
        return std::vector<std::string>{"ERR SYNTAX"};
    }
    if (lower_token(parts[1]) != "target") {
        return std::vector<std::string>{"ERR ARG"};
    }
    int target_id = 0;
    if (!parse_int(parts[2], 1, TARGET_COUNT, target_id)) {
        return std::vector<std::string>{"ERR ARG"};
    }
    Target *target = find_target(k, target_id);
    if (target == nullptr) {
        return std::vector<std::string>{"ERR ID"};
    }
    std::string status = target->conquered ? "conquered" : "free";
    std::string line = "TARGET id=" + std::to_string(target->id);
    line += " name=" + target->name;
    line += " defense=" + std::to_string(target->defense);
    line += " loot=" + std::to_string(target->loot);
    line += " status=" + status;
    return std::vector<std::string>{line};
}
