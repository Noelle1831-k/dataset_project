#include "app.hpp"

#include <algorithm>

using namespace std;

namespace app {

vector<Soldier> rankSoldiers(const World &world, int k) {
    vector<Soldier> ordered = world.soldiers;
    sort(ordered.begin(), ordered.end(), [](const Soldier &a, const Soldier &b) {
        if (a.score != b.score) {
            return a.score > b.score;
        }
        return a.id < b.id;
    });
    int limit = k;
    if (limit > (int)ordered.size()) {
        limit = (int)ordered.size();
    }
    if (limit < 1) {
        return vector<Soldier>();
    }
    ordered.resize(limit);
    return ordered;
}

vector<Enemy> sortContacts(const vector<Enemy> &enemies) {
    vector<Enemy> ordered = enemies;
    sort(ordered.begin(), ordered.end(), [](const Enemy &a, const Enemy &b) {
        if (a.threat != b.threat) {
            return a.threat > b.threat;
        }
        return a.id < b.id;
    });
    return ordered;
}

string rankReport(const World &world, int k) {
    vector<Soldier> rows = rankSoldiers(world, k);
    string out = "RANK n=" + to_string((int)rows.size());
    int pos = 1;
    for (int i = 0; i < (int)rows.size(); i++) {
        out += "\nPOS " + to_string(pos) + " id=" + to_string(rows[i].id) +
               " score=" + to_string(rows[i].score) + " kills=" + to_string(rows[i].kills);
        pos += 1;
    }
    return out;
}

}  // namespace app
