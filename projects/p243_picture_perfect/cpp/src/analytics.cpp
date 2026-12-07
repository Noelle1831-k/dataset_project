#include "app.hpp"

#include <algorithm>

using namespace std;

namespace {

string err(const string &code) {
    return "ERR " + code;
}

}  // namespace

vector<string> cmd_eval(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 1) {
        return vector<string>{err("ARGS")};
    }
    if (!store.initialized) {
        return vector<string>{err("NO_BOARD")};
    }
    int total = 0;
    int placed = 0;
    int correct = 0;
    int best = 0;
    for (map<string, Piece>::const_iterator it = store.pieces.begin();
         it != store.pieces.end(); ++it) {
        const Piece &piece = it->second;
        if (piece.pr < 0) {
            continue;
        }
        int fit = compute_fit(store, piece);
        total += fit;
        placed += 1;
        if (fit > best) {
            best = fit;
        }
        if (piece.pr == piece.trow && piece.pc == piece.tcol && piece.rot == piece.base) {
            correct += 1;
        }
    }
    return vector<string>{"EVAL " + to_string(total) + " " + to_string(placed) + " " +
                          to_string(correct) + " " + to_string(best)};
}

vector<string> cmd_stats(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 1) {
        return vector<string>{err("ARGS")};
    }
    if (!store.initialized) {
        return vector<string>{err("NO_BOARD")};
    }
    vector<int> fits;
    int correct = 0;
    int rot_counts[4] = {0, 0, 0, 0};
    for (map<string, Piece>::const_iterator it = store.pieces.begin();
         it != store.pieces.end(); ++it) {
        const Piece &piece = it->second;
        rot_counts[piece.rot] += 1;
        if (piece.pr < 0) {
            continue;
        }
        int fit = compute_fit(store, piece);
        fits.push_back(fit);
        if (piece.pr == piece.trow && piece.pc == piece.tcol && piece.rot == piece.base) {
            correct += 1;
        }
    }
    sort(fits.begin(), fits.end());
    int placed = static_cast<int>(fits.size());
    int avg = 0;
    int median = 0;
    int best = 0;
    int worst = 0;
    if (placed > 0) {
        int total = 0;
        for (int index = 0; index < placed; index += 1) {
            total += fits[index];
        }
        avg = total / placed;
        median = fits[(placed - 1) / 2];
        best = fits[placed - 1];
        worst = fits[0];
    }
    int pairs = 0;
    int same = 0;
    int near = 0;
    int drs[2] = {1, 0};
    int dcs[2] = {0, 1};
    for (map<string, Piece>::const_iterator it = store.pieces.begin();
         it != store.pieces.end(); ++it) {
        const Piece &piece = it->second;
        if (piece.pr < 0) {
            continue;
        }
        for (int index = 0; index < 2; index += 1) {
            string oid = store.occupant(piece.pr + drs[index], piece.pc + dcs[index]);
            if (oid.empty() || oid == piece.pid) {
                continue;
            }
            map<string, Piece>::const_iterator other = store.pieces.find(oid);
            if (other == store.pieces.end()) {
                continue;
            }
            pairs += 1;
            int diff = abs(piece.tone - other->second.tone);
            if (diff == 0) {
                same += 1;
            } else if (diff <= 5) {
                near += 1;
            }
        }
    }
    vector<string> lines;
    lines.push_back("STATS pieces=" + to_string(store.pieces.size()) + " placed=" +
                    to_string(placed) + " correct=" + to_string(correct) + " avg=" +
                    to_string(avg) + " median=" + to_string(median) + " best=" +
                    to_string(best) + " worst=" + to_string(worst));
    lines.push_back("EDGES pairs=" + to_string(pairs) + " same=" + to_string(same) +
                    " near=" + to_string(near));
    lines.push_back("ROT " + to_string(rot_counts[0]) + " " + to_string(rot_counts[1]) + " " +
                    to_string(rot_counts[2]) + " " + to_string(rot_counts[3]));
    lines.push_back("END");
    return lines;
}
