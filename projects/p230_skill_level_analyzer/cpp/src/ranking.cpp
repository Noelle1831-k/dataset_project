#include "app.hpp"

#include <algorithm>

using namespace std;

vector<RankRow> position_rows(const Store &store, int limit) {
    vector<Skill> ordered;
    store.values(ordered);
    sort(ordered.begin(), ordered.end(), [](const Skill &left, const Skill &right) {
        int left_score = difficulty(left);
        int right_score = difficulty(right);
        if (left_score != right_score) {
            return left_score > right_score;
        }
        if (left.id != right.id) {
            return left.id < right.id;
        }
        return left.name < right.name;
    });
    vector<RankRow> rows;
    int position = 1;
    for (size_t index = 0; index < ordered.size(); index++) {
        if (position > limit) {
            break;
        }
        RankRow row;
        row.position = position;
        row.skill = ordered[index];
        row.score = difficulty(row.skill);
        row.tier = tier_for(row.score);
        rows.push_back(row);
        position += 1;
    }
    return rows;
}
