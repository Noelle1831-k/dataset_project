#include "app.hpp"

using namespace std;

struct RankRow {
    int id;
    long long motion;
};

static bool rankBefore(const RankRow &a, const RankRow &b) {
    if (a.motion != b.motion) {
        return a.motion > b.motion;
    }
    return a.id < b.id;
}

string cmdRank(Store &store, const vector<string> &args) {
    if (args.size() != 1) {
        return "ERR ARG";
    }
    if (!isDigitToken(args[0])) {
        return "ERR TYPE";
    }
    long long parsed = 0;
    if (!parseRange(args[0], 1, 1000000, parsed)) {
        return "ERR RANGE";
    }
    vector<RankRow> rows;
    for (size_t i = 0; i < store.tracks.size(); i++) {
        RankRow row;
        row.id = store.tracks[i].id;
        row.motion = trackMotion(store.tracks[i]);
        rows.push_back(row);
    }
    sort(rows.begin(), rows.end(), rankBefore);
    if ((long long)rows.size() < parsed) {
        parsed = (long long)rows.size();
    }
    ostringstream out;
    out << "RANK " << parsed;
    for (long long i = 0; i < parsed; i++) {
        out << "\nR " << (i + 1) << " " << rows[(size_t)i].id << " "
            << rows[(size_t)i].motion;
    }
    return out.str();
}
