#include "app.hpp"
#include <algorithm>
using namespace std;

namespace query {

vector<QueryRow> queryRows(const store::Town &town,
                           const string &typeFilter, int minLevel) {
    vector<QueryRow> rows;
    for (const store::Building &item : town.buildings) {
        if (typeFilter != "ALL" && item.type != typeFilter) {
            continue;
        }
        if (item.level < minLevel) {
            continue;
        }
        rows.push_back({item.id, item.type, item.slot, item.level,
                        ranking::scoreOf(town, item)});
    }
    sort(rows.begin(), rows.end(), [](const QueryRow &left,
                                      const QueryRow &right) {
        return left.id < right.id;
    });
    return rows;
}

}  // namespace query
