#include "app.hpp"

namespace city {

string doRank(const City &c, const vector<string> &args) {
    if (args.empty() || args.size() > 2) {
        return formatErr("ARGS");
    }
    int limit = 0;
    if (!parseIntStrict(args[0], limit)) {
        return formatErr("ARGS");
    }
    if (limit <= 0) {
        return formatErr("RANGE");
    }
    int type = -1;
    if (args.size() == 2) {
        type = parseType(args[1]);
        if (type < 0) {
            return formatErr("TYPE");
        }
    }
    vector<const Building *> picked = selectByType(c, type);
    vector<int> dist = roadDistances(c);
    vector<pair<const Building *, long long>> scored;
    for (int i = 0; i < static_cast<int>(picked.size()); i = i + 1) {
        int distance = buildingDistance(c, dist, *picked[i]);
        int served = (distance >= 0 && distance <= SERVED_RANGE) ? 1 : 0;
        scored.push_back(make_pair(picked[i], contribution(*picked[i], served)));
    }
    sort(scored.begin(), scored.end(),
         [](const pair<const Building *, long long> &left,
            const pair<const Building *, long long> &right) {
             if (left.second != right.second) {
                 return left.second > right.second;
             }
             return left.first->id < right.first->id;
         });
    if (limit > static_cast<int>(scored.size())) {
        limit = static_cast<int>(scored.size());
    }
    string out = "RANK " + to_string(limit);
    for (int i = 0; i < limit; i = i + 1) {
        int position = i + 1;
        out = out + "\n#" + to_string(position) + " " + to_string(scored[i].first->id);
        out = out + " " + TYPE_NAMES[scored[i].first->type] + " VAL ";
        out = out + to_string(scored[i].second);
    }
    return out;
}

}  // namespace city
