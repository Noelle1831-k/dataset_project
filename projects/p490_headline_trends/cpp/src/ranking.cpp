#include "app.hpp"
using namespace std;

long long score_of(const Item &item, long long clock) {
    long long age = clock - item.created_at;
    if (age < 0) {
        age = 0;
    }
    long long fresh = 5000 - age * 7;
    if (fresh < 0) {
        fresh = 0;
    }
    long long engage = item.views * 100 + item.reactions * 50;
    long long quality = 1000 + div_trunc(item.sentiment, 10);
    if (quality < 0) {
        quality = 0;
    }
    return (engage * quality) / 1000 + fresh;
}

static bool ranked_before(const Item &left, const Item &right, long long clock) {
    long long a = score_of(left, clock);
    long long b = score_of(right, clock);
    if (a != b) {
        return a > b;
    }
    return left.ident < right.ident;
}

vector<Item> top_k(Globals &g, long long limit) {
    vector<Item> ordered = g.items;
    long long clock = g.clock;
    sort(ordered.begin(), ordered.end(), [clock](const Item &left, const Item &right) {
        return ranked_before(left, right, clock);
    });
    if (limit >= 0 && limit < (long long) ordered.size()) {
        ordered.resize((size_t) limit);
    }
    return ordered;
}
