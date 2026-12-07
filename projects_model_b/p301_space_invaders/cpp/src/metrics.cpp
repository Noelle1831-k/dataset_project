#include "common.hpp"
using namespace std;
using namespace engine;

i64 engine::mean_bp(i64 total, i64 count) {
    if (count <= 0) return 0;
    return (total * 10000) / count;
}

int engine::median_int(vector<int> values) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    const size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) return values[middle];
    const long long pair = static_cast<long long>(values[middle - 1]) + values[middle];
    return static_cast<int>(pair / 2);
}

string engine::describe_stats(const vector<Alien>& rows, const Registry& registry) {
    const int total = static_cast<int>(rows.size());
    const int alive = registry.alive_count();
    const int dead = total - alive;
    const int hp_now = registry.hp_total();
    int hp_cap = 0;
    int x_total = 0;
    vector<int> positions;
    for (const Alien& alien : rows) {
        hp_cap += alien.max_hp;
        x_total += alien.x;
        positions.push_back(alien.x);
    }
    ostringstream out;
    out << "STATS total=" << total << " alive=" << alive << " dead=" << dead
        << " hp=" << hp_now << " hp_max=" << hp_cap
        << " x_mean_bp=" << mean_bp(x_total, total)
        << " x_median=" << median_int(positions);
    return out.str();
}
