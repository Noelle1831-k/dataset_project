#include "app.hpp"

#include <algorithm>

using namespace std;

namespace ranking {

static bool rank_less(const Event &left, const Event &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    if (left.start != right.start) {
        return left.start < right.start;
    }
    if (left.end != right.end) {
        return left.end < right.end;
    }
    return left.ident < right.ident;
}

vector<Event> top_events(const Store &store, int limit) {
    vector<Event> ordered = store.all_events();
    sort(ordered.begin(), ordered.end(), rank_less);
    vector<Event> selected;
    int index = 0;
    while (index < static_cast<int>(ordered.size()) && index < limit) {
        selected.push_back(ordered[index]);
        index += 1;
    }
    return selected;
}

int rank_position(const Store &store, int ident) {
    vector<Event> ordered = top_events(store, store.count());
    for (size_t index = 0; index < ordered.size(); index += 1) {
        if (ordered[index].ident == ident) {
            return static_cast<int>(index) + 1;
        }
    }
    return 0;
}

}
