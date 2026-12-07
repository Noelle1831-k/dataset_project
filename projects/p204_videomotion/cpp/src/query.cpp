#include "app.hpp"

#include <algorithm>

using namespace std;

namespace query {

bool overlaps(const Event &event, int low, int high) {
    return event.start < high && event.end > low;
}

vector<Event> query_range(const Store &store, int low, int high) {
    vector<Event> selected;
    vector<Event> all = store.all_events();
    for (size_t index = 0; index < all.size(); index += 1) {
        if (overlaps(all[index], low, high)) {
            selected.push_back(all[index]);
        }
    }
    sort(selected.begin(), selected.end(), [](const Event &left, const Event &right) {
        if (left.start != right.start) {
            return left.start < right.start;
        }
        if (left.end != right.end) {
            return left.end < right.end;
        }
        return left.ident < right.ident;
    });
    return selected;
}

int covering_span(const vector<Event> &events) {
    if (events.empty()) {
        return 0;
    }
    vector<Event> ordered = events;
    sort(ordered.begin(), ordered.end(), [](const Event &left, const Event &right) {
        if (left.start != right.start) {
            return left.start < right.start;
        }
        return left.ident < right.ident;
    });
    int total = 0;
    int left = ordered[0].start;
    int right = ordered[0].end;
    for (size_t index = 1; index < ordered.size(); index += 1) {
        const Event &item = ordered[index];
        if (item.start <= right) {
            if (item.end > right) {
                right = item.end;
            }
        } else {
            total += right - left;
            left = item.start;
            right = item.end;
        }
    }
    total += right - left;
    return total;
}

}
