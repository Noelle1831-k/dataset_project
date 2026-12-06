#include "app.hpp"

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

std::vector<Shot*> query_select(Store& store, const std::string& player, int status) {
    std::vector<Shot*> chosen;
    for (Shot& shot : store.shots) {
        if (player != "*" && shot.player != player) {
            continue;
        }
        if (status == 1 && shot.made != 1) {
            continue;
        }
        if (status == 2 && shot.made != 0) {
            continue;
        }
        chosen.push_back(&shot);
    }
    std::sort(chosen.begin(), chosen.end(), [](const Shot* left, const Shot* right) {
        if (left->distance != right->distance) {
            return left->distance < right->distance;
        }
        return left->id < right->id;
    });
    return chosen;
}

std::size_t query_list(Store& store, const std::string& player, int status) {
    std::vector<Shot*> chosen = query_select(store, player, status);
    for (const Shot* shot : chosen) {
        std::cout << "SHOT " << shot->id << " " << shot->player << " " << type_name(shot->type)
                  << " " << shot->distance << " " << shot->made << "\n";
    }
    std::cout << "TOTAL " << chosen.size() << "\n";
    return chosen.size();
}
