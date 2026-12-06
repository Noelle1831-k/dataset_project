#include "app.hpp"

#include <algorithm>

using namespace std;

namespace query {

static bool by_identifier(const Territory *left, const Territory *right) {
    return left->id < right->id;
}

void run(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        parser::error("SYNTAX");
        return;
    }
    int terrain = parser::terrain_id(tokens[1]);
    int minimum = 0;
    if (terrain < 0) {
        parser::error("TERRAIN");
        return;
    }
    if (!parser::parse_nonneg(tokens[2], &minimum)) {
        parser::error("ARG");
        return;
    }
    vector<Territory *> matches;
    for (size_t index = 0; index < store.items.size(); index += 1) {
        Territory *item = &store.items[index];
        if (terrain != 5 && item->terrain != terrain) {
            continue;
        }
        if (item->power < minimum) {
            continue;
        }
        matches.push_back(item);
    }
    sort(matches.begin(), matches.end(), by_identifier);
    cout << "OK QUERY " << matches.size() << "\n";
    for (size_t index = 0; index < matches.size(); index += 1) {
        Territory *item = matches[index];
        int score = parser::territory_score(item->power, item->loyalty, item->terrain);
        cout << "T " << item->id << " " << item->name << " "
             << parser::terrain_name(item->terrain) << " " << item->power << " "
             << item->loyalty << " " << score << "\n";
    }
}

}
