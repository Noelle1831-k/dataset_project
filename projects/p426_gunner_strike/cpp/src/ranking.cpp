#include "app.hpp"

bool enemy_less(const Enemy &left, const Enemy &right)
{
    int left_alive = left.alive ? 0 : 1;
    int right_alive = right.alive ? 0 : 1;
    if (left_alive != right_alive) {
        return left_alive < right_alive;
    }
    if (left.reward != right.reward) {
        return left.reward > right.reward;
    }
    if (left.hp != right.hp) {
        return left.hp > right.hp;
    }
    return left.id < right.id;
}

void ordered_enemies(const Game &game, std::vector<Enemy> &out)
{
    out = game.enemies;
    std::sort(out.begin(), out.end(), enemy_less);
}

std::string cmd_rank(const Game &game, const std::vector<std::string> &args)
{
    if (!game.init) {
        return "ERR NOINIT";
    }
    if (args.size() < 1) {
        return "ERR ARG";
    }
    std::string mode = args[0];
    int limit = 0;
    if (mode == "top") {
        if (args.size() != 2) {
            return "ERR ARG";
        }
        if (!parse_int(args[1], &limit)) {
            return "ERR RANGE";
        }
        if (limit < 1 || limit > 12) {
            return "ERR RANGE";
        }
    } else {
        if (args.size() != 1) {
            return "ERR ARG";
        }
        if (mode != "all" && mode != "alive" && mode != "dead") {
            return "ERR MODE";
        }
    }
    std::vector<Enemy> items;
    ordered_enemies(game, items);
    std::vector<Enemy> kept;
    int take = 0;
    for (std::size_t i = 0; i < items.size(); i += 1) {
        const Enemy &record = items[i];
        if (mode == "top") {
            if (take >= limit) {
                break;
            }
            kept.push_back(record);
            take += 1;
            continue;
        }
        if (mode == "all" || (mode == "alive" && record.alive)
            || (mode == "dead" && !record.alive)) {
            kept.push_back(record);
        }
    }
    std::string out = "RANK " + std::to_string(kept.size());
    for (std::size_t i = 0; i < kept.size(); i += 1) {
        const Enemy &record = kept[i];
        int flag = record.alive ? 1 : 0;
        out += "\n" + std::to_string((int) i + 1) + " " + record.id + " "
            + std::to_string(record.hp) + " " + std::to_string(record.reward)
            + " " + std::to_string(flag);
    }
    return out;
}
