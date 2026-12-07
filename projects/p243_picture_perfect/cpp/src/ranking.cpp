#include "app.hpp"

#include <algorithm>

using namespace std;

namespace {

string err(const string &code) {
    return "ERR " + code;
}

struct RankRow {
    int fit;
    string pid;
};

bool rank_before(const RankRow &left, const RankRow &right) {
    if (left.fit != right.fit) {
        return left.fit > right.fit;
    }
    return left.pid < right.pid;
}

}  // namespace

int compute_fit(const Store &store, const Piece &piece) {
    if (piece.pr < 0) {
        return 0;
    }
    int dist = abs(piece.pr - piece.trow) + abs(piece.pc - piece.tcol);
    int pos = 40 - 8 * dist;
    if (pos < 0) {
        pos = 0;
    }
    int fit = pos;
    if (piece.rot == piece.base) {
        fit += 20;
    }
    int drs[4] = {-1, 1, 0, 0};
    int dcs[4] = {0, 0, -1, 1};
    for (int index = 0; index < 4; index += 1) {
        int nr = piece.pr + drs[index];
        int nc = piece.pc + dcs[index];
        if (!store.in_bounds(nr, nc)) {
            continue;
        }
        string oid = store.occupant(nr, nc);
        if (oid.empty() || oid == piece.pid) {
            continue;
        }
        map<string, Piece>::const_iterator it = store.pieces.find(oid);
        if (it == store.pieces.end()) {
            continue;
        }
        int diff = abs(piece.tone - it->second.tone);
        if (diff == 0) {
            fit += 10;
        } else if (diff <= 5) {
            fit += 4;
        }
    }
    return fit;
}

vector<string> cmd_fit(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return vector<string>{err("ARGS")};
    }
    if (!store.initialized) {
        return vector<string>{err("NO_BOARD")};
    }
    map<string, Piece>::const_iterator it = store.pieces.find(tokens[1]);
    if (it == store.pieces.end()) {
        return vector<string>{err("NO_PIECE")};
    }
    return vector<string>{"FIT " + it->second.pid + " " + to_string(compute_fit(store, it->second))};
}

vector<string> cmd_rank(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return vector<string>{err("ARGS")};
    }
    if (!store.initialized) {
        return vector<string>{err("NO_BOARD")};
    }
    long long limit = 0;
    if (!parse_int(tokens[1], limit)) {
        return vector<string>{err("ARGS")};
    }
    if (limit < 1) {
        return vector<string>{err("RANGE")};
    }
    vector<RankRow> rows;
    for (map<string, Piece>::const_iterator it = store.pieces.begin();
         it != store.pieces.end(); ++it) {
        RankRow row;
        row.fit = compute_fit(store, it->second);
        row.pid = it->second.pid;
        rows.push_back(row);
    }
    sort(rows.begin(), rows.end(), rank_before);
    int take = static_cast<int>(rows.size());
    if (limit < take) {
        take = static_cast<int>(limit);
    }
    vector<string> lines;
    for (int index = 0; index < take; index += 1) {
        lines.push_back("RANK " + to_string(index + 1) + " " + rows[index].pid + " " +
                        to_string(rows[index].fit));
    }
    lines.push_back("END " + to_string(take));
    return lines;
}
