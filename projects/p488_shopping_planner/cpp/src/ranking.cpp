#include "app.hpp"

long long lineCost(const Item &item) {
    return (long long)item.qty * item.price;
}

static bool rankLess(const Item &left, const Item &right) {
    long long costLeft = lineCost(left);
    long long costRight = lineCost(right);
    if (costLeft != costRight) {
        return costLeft > costRight;
    }
    if (left.priority != right.priority) {
        return left.priority > right.priority;
    }
    return left.id < right.id;
}

vector<Item> rankedUnchecked(int listId) {
    vector<Item> picks = uncheckedOf(listId);
    sort(picks.begin(), picks.end(), rankLess);
    return picks;
}

void handleTop(const vector<string> &tokens) {
    if (tokens.size() != 3) {
        printf("ERR ARG\n");
        return;
    }
    bool ok = false;
    int listId = requireInt(tokens[1], 1, 1000000, ok);
    if (!ok) {
        return;
    }
    int limit = requireInt(tokens[2], 1, 1000, ok);
    if (!ok) {
        return;
    }
    if (findList(listId) == NULL) {
        printf("ERR NO_LIST\n");
        return;
    }
    vector<Item> picks = rankedUnchecked(listId);
    if ((int)picks.size() > limit) {
        picks.resize((size_t)limit);
    }
    printf("TOP %d", (int)picks.size());
    for (size_t pos = 0; pos < picks.size(); ++pos) {
        printf(" %d:%lld", picks[pos].id, lineCost(picks[pos]));
    }
    printf("\n");
}
