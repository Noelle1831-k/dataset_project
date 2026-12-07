#include "app.hpp"

using namespace std;

vector<CascadeRecord> topRecords(const Game &game, int limit) {
    vector<CascadeRecord> ordered = game.cascades;
    sort(ordered.begin(), ordered.end(),
        [](const CascadeRecord &left, const CascadeRecord &right) {
            if (left.gain != right.gain) {
                return left.gain > right.gain;
            }
            if (left.combo != right.combo) {
                return left.combo > right.combo;
            }
            if (left.cleared != right.cleared) {
                return left.cleared > right.cleared;
            }
            return left.move < right.move;
        });
    if (static_cast<int>(ordered.size()) > limit) {
        ordered.resize(limit);
    }
    return ordered;
}

string formatRank(const vector<CascadeRecord> &records) {
    if (records.empty()) {
        return "RANK 0";
    }
    ostringstream out;
    out << "RANK " << records.size();
    for (int i = 0; i < static_cast<int>(records.size()); i += 1) {
        const CascadeRecord &record = records[i];
        out << " " << record.move << ":" << record.combo << ":"
            << record.cleared << ":" << record.gain;
    }
    return out.str();
}

string rankQuery(const Game &game, int limit) {
    vector<CascadeRecord> selected = topRecords(game, limit);
    return formatRank(selected);
}
