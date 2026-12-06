#include "app.hpp"

std::vector<Animal> rank_animals(const Engine &engine, int limit) {
    std::vector<Animal> animals = engine.animals;
    std::sort(animals.begin(), animals.end(), [](const Animal &left, const Animal &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        if (left.rarity != right.rarity) {
            return left.rarity > right.rarity;
        }
        return left.id < right.id;
    });
    int take = limit;
    if (take > static_cast<int>(animals.size())) {
        take = static_cast<int>(animals.size());
    }
    std::vector<Animal> rows;
    int index = 0;
    while (index < take) {
        rows.push_back(animals[static_cast<std::size_t>(index)]);
        index += 1;
    }
    return rows;
}

int best_score(const Engine &engine) {
    int top = 0;
    bool first = true;
    for (const Animal &animal : engine.animals) {
        if (first || animal.score > top) {
            top = animal.score;
            first = false;
        }
    }
    return top;
}
