#include "common.hpp"
using namespace std;
using namespace engine;
namespace engine {
i64 meanValue(const vector<i64> &values) {
    if (values.empty()) return 0;
    i64 total = 0;
    for (i64 value : values) total += value;
    return total / static_cast<i64>(values.size());
}

i64 medianValue(vector<i64> values) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}

string renderSummary(const Game &game) {
    vector<i64> prices;
    vector<i64> qualities;
    for (const MenuItem &item : game.menu) {
        prices.push_back(item.price);
        qualities.push_back(item.quality);
    }
    ostringstream out;
    out << "REPORT mode=summary tick=" << game.tick << " budget=" << game.budget
        << " reputation=" << game.reputation << " staff=" << game.staff.size()
        << " menu=" << game.menu.size() << " served=" << game.served << " turned=" << game.turned
        << " revenue=" << game.revenue << " cost=" << game.cost << " profit=" << game.revenue - game.cost
        << " mean_price=" << meanValue(prices) << " median_price=" << medianValue(prices)
        << " mean_quality=" << meanValue(qualities);
    return out.str();
}

string renderTop(const vector<MenuItem> &menu, const string &key, i64 limit) {
    Ranking rows = topMenu(menu, key, limit);
    ostringstream out;
    out << "REPORT mode=top key=" << key << " n=" << rows.size() << " items=";
    if (rows.empty()) out << "-";
    for (size_t index = 0; index < rows.size(); ++index) {
        if (index) out << ",";
        out << rows[index].first << ":" << rows[index].second;
    }
    return out.str();
}

string renderFilter(const Game &game, const string &kind, i64 low, i64 high) {
    vector<string> ids;
    if (kind == "menu") ids = filterMenu(game.menu, low, high);
    else if (kind == "staff") ids = filterStaff(game.staff, low, high);
    else throw Error("BAD_ARG");
    ostringstream out;
    out << "REPORT mode=filter kind=" << kind << " count=" << ids.size() << " ids=";
    if (ids.empty()) out << "-";
    for (size_t index = 0; index < ids.size(); ++index) {
        if (index) out << ",";
        out << ids[index];
    }
    return out.str();
}
} // namespace engine
