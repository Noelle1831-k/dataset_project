#include "app.hpp"

vector<Item> uncheckedOf(int listId) {
    vector<Item> picked;
    for (size_t pos = 0; pos < items.size(); ++pos) {
        if (items[pos].list_id == listId && items[pos].done == 0) {
            picked.push_back(items[pos]);
        }
    }
    return picked;
}

bool routeKeyLess(const Item &left, const Item &right, int currentZone) {
    int dzLeft = abs(left.zone - currentZone);
    int dzRight = abs(right.zone - currentZone);
    if (dzLeft != dzRight) {
        return dzLeft < dzRight;
    }
    if (left.zone != right.zone) {
        return left.zone < right.zone;
    }
    if (left.priority != right.priority) {
        return left.priority > right.priority;
    }
    return left.id < right.id;
}

void planRoute(int listId, vector<Item> &ordered, long long &distance) {
    vector<Item> pending = uncheckedOf(listId);
    ordered.clear();
    distance = 0;
    int current = 0;
    while (!pending.empty()) {
        size_t bestPos = 0;
        for (size_t pos = 1; pos < pending.size(); ++pos) {
            if (routeKeyLess(pending[pos], pending[bestPos], current)) {
                bestPos = pos;
            }
        }
        distance += abs(pending[bestPos].zone - current);
        current = pending[bestPos].zone;
        ordered.push_back(pending[bestPos]);
        pending.erase(pending.begin() + bestPos);
    }
    distance += abs(current);
}

void handleRoute(const vector<string> &tokens) {
    if (tokens.size() != 2) {
        printf("ERR ARG\n");
        return;
    }
    bool ok = false;
    int listId = requireInt(tokens[1], 1, 1000000, ok);
    if (!ok) {
        return;
    }
    if (findList(listId) == NULL) {
        printf("ERR NO_LIST\n");
        return;
    }
    vector<Item> ordered;
    long long distance = 0;
    planRoute(listId, ordered, distance);
    printf("ROUTE %d %d %lld", listId, (int)ordered.size(), distance);
    for (size_t pos = 0; pos < ordered.size(); ++pos) {
        printf(" %d", ordered[pos].id);
    }
    printf("\n");
}

void handleFilter(const vector<string> &tokens) {
    if (tokens.size() != 3) {
        printf("ERR ARG\n");
        return;
    }
    bool ok = false;
    int listId = requireInt(tokens[1], 1, 1000000, ok);
    if (!ok) {
        return;
    }
    if (findList(listId) == NULL) {
        printf("ERR NO_LIST\n");
        return;
    }
    const string &category = tokens[2];
    if (category != "*" && !validWord(category, 16)) {
        printf("ERR NAME\n");
        return;
    }
    vector<int> hits;
    vector<Item> pool = uncheckedOf(listId);
    for (size_t pos = 0; pos < pool.size(); ++pos) {
        if (category == "*" || pool[pos].category == category) {
            hits.push_back(pool[pos].id);
        }
    }
    sort(hits.begin(), hits.end());
    printf("FILTER %d", (int)hits.size());
    for (size_t pos = 0; pos < hits.size(); ++pos) {
        printf(" %d", hits[pos]);
    }
    printf("\n");
}
