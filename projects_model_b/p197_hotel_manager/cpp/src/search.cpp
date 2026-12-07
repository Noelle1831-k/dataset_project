#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::used_rooms(HotelState &state, const string &kind) {
    return static_cast<i64>(state.registry.used_rooms(kind));
}

vector<Booking *> engine::ranked_active(Registry &registry) {
    vector<Booking *> selected = registry.active();
    sort(selected.begin(), selected.end(),
         [](const Booking *left, const Booking *right) {
             if (left->rate != right->rate) {
                 return left->rate > right->rate;
             }
             return left->id < right->id;
         });
    return selected;
}

vector<i64> engine::active_rates(Registry &registry) {
    vector<i64> rates;
    for (Booking *booking : registry.active()) {
        rates.push_back(booking->rate);
    }
    return rates;
}

string engine::top_booking(Registry &registry) {
    vector<Booking *> ranked = ranked_active(registry);
    if (ranked.empty()) {
        return "none";
    }
    return ranked.front()->id;
}
