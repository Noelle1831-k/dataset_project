#include "app.hpp"

using namespace std;

long long threat_score(const Entity &entity) {
    return static_cast<long long>(entity.hp) * entity.atk + entity.gold;
}

vector<string> top_monsters(Game &game, int amount) {
    vector<Entity *> living = sorted_entities(game, 'M', true);
    sort(living.begin(), living.end(), [](Entity *left, Entity *right) {
        long long left_score = threat_score(*left);
        long long right_score = threat_score(*right);
        if (left_score != right_score) {
            return left_score > right_score;
        }
        return left->id < right->id;
    });
    vector<string> lines;
    int position = 1;
    for (size_t i = 0; i < living.size() && position <= amount; i += 1) {
        Entity *monster = living[i];
        lines.push_back("RANK " + to_string(position) + " " + monster->id + " " +
                        to_string(threat_score(*monster)));
        position += 1;
    }
    lines.push_back("END " + to_string(lines.size()));
    return lines;
}
