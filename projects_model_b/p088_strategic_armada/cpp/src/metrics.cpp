#include "common.hpp"
using namespace std;
using namespace engine;

static i64 median(vector<i64> values) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    size_t mid = values.size() / 2;
    if (values.size() % 2 == 1) return values[mid];
    return (values[mid - 1] + values[mid]) / 2;
}

vector<string> engine::evaluate_metrics(const Registry &registry, const OperationEngine &engine) {
    StatusCounts counts = registry.counts();
    vector<Ship> ships = registry.all_ships();
    vector<i64> attacks;
    i64 total = 0;
    for (const Ship &ship : ships) { attacks.push_back(ship.attack); total += ship.attack; }
    i64 mean = attacks.empty() ? 0 : total / static_cast<i64>(attacks.size());
    i64 maximum = 0;
    if (!attacks.empty()) maximum = *max_element(attacks.begin(), attacks.end());
    i64 outliers = 0;
    for (i64 value : attacks) if (value > mean * 2) outliers += 1;
    vector<string> lines;
    lines.push_back("FLEET ships=" + to_string(ships.size()) + " ready=" + to_string(counts.ready) +
        " deployed=" + to_string(counts.deployed) + " destroyed=" + to_string(counts.destroyed) +
        " damaged=" + to_string(counts.damaged) + " funds=" + to_string(engine.funds()) +
        " fuel=" + to_string(engine.fuel()) + " turn=" + to_string(engine.turn()));
    lines.push_back("STATS totalAttack=" + to_string(total) + " meanAttack=" + to_string(mean) +
        " medianAttack=" + to_string(median(attacks)) + " maxAttack=" + to_string(maximum) +
        " outliers=" + to_string(outliers));
    sort(ships.begin(), ships.end(), [](const Ship &a, const Ship &b) {
        if (a.attack != b.attack) return a.attack > b.attack;
        return a.ident < b.ident;
    });
    string top = "-";
    if (!ships.empty()) {
        top = "";
        size_t limit = min<size_t>(3, ships.size());
        for (size_t i = 0; i < limit; ++i) {
            if (i > 0) top += " ";
            top += ships[i].ident + ":" + to_string(ships[i].attack);
        }
    }
    lines.push_back("TOP " + top);
    return lines;
}
