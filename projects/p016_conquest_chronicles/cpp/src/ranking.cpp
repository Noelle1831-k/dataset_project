#include "app.hpp"

#include <algorithm>

using namespace std;

namespace ranking {

struct Ranked {
    int score;
    int id;
};

static bool compare_rank(const Ranked &left, const Ranked &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    return left.id < right.id;
}

void run(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        parser::error("SYNTAX");
        return;
    }
    int limit = 0;
    if (!parser::parse_int(tokens[1], &limit) || limit < 1 || limit > 1000000) {
        parser::error("ARG");
        return;
    }
    vector<Ranked> scored;
    for (size_t index = 0; index < store.items.size(); index += 1) {
        Territory *item = &store.items[index];
        Ranked row;
        row.score = parser::territory_score(item->power, item->loyalty, item->terrain);
        row.id = item->id;
        scored.push_back(row);
    }
    sort(scored.begin(), scored.end(), compare_rank);
    int actual = min(limit, static_cast<int>(scored.size()));
    cout << "OK RANK " << actual << "\n";
    for (int index = 0; index < actual; index += 1) {
        cout << "R " << index + 1 << " " << scored[index].id
             << " " << scored[index].score << "\n";
    }
}

}
