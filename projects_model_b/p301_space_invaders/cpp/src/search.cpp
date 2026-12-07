#include "common.hpp"
using namespace std;
using namespace engine;

vector<Alien> engine::filter_roster(const vector<Alien>& rows, const optional<string>& kind) {
    if (!kind.has_value()) return rows;
    vector<Alien> chosen;
    for (const Alien& alien : rows) {
        if (kind_name(alien.kind) == kind.value()) chosen.push_back(alien);
    }
    return chosen;
}

vector<Alien> engine::top_aliens(const vector<Alien>& rows, int limit) {
    if (limit < 1) return {};
    vector<Alien> ranked = rows;
    sort(ranked.begin(), ranked.end(), [](const Alien& left, const Alien& right) {
        if (left.points != right.points) return left.points > right.points;
        return left.aid < right.aid;
    });
    if (static_cast<int>(ranked.size()) > limit) {
        ranked.resize(static_cast<size_t>(limit));
    }
    return ranked;
}
