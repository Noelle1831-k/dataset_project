#include "app.hpp"

#include <algorithm>

using namespace std;

namespace {

string err(const string &code) {
    return "ERR " + code;
}

string piece_line(const Piece &piece) {
    return "PIECE " + piece.pid + " " + to_string(piece.trow) + " " +
           to_string(piece.tcol) + " " + to_string(piece.base) + " " +
           to_string(piece.rot) + " " + to_string(piece.tone) + " " +
           to_string(piece.pr) + " " + to_string(piece.pc);
}

struct FitRow {
    int fit;
    string pid;
};

bool fit_before(const FitRow &left, const FitRow &right) {
    if (left.fit != right.fit) {
        return left.fit > right.fit;
    }
    return left.pid < right.pid;
}

vector<string> query_tone(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 4) {
        return vector<string>{err("ARGS")};
    }
    long long lo = 0;
    long long hi = 0;
    if (!parse_int(tokens[2], lo) || !parse_int(tokens[3], hi)) {
        return vector<string>{err("ARGS")};
    }
    if (lo < 0 || lo > 99 || hi < 0 || hi > 99 || lo > hi) {
        return vector<string>{err("RANGE")};
    }
    vector<string> lines;
    int count = 0;
    for (map<string, Piece>::const_iterator it = store.pieces.begin();
         it != store.pieces.end(); ++it) {
        const Piece &piece = it->second;
        if (piece.tone >= lo && piece.tone <= hi) {
            lines.push_back(piece_line(piece));
            count += 1;
        }
    }
    lines.push_back("END " + to_string(count));
    return lines;
}

vector<string> query_row(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return vector<string>{err("ARGS")};
    }
    long long row = 0;
    if (!parse_int(tokens[2], row)) {
        return vector<string>{err("ARGS")};
    }
    if (row < 0 || row >= store.rows) {
        return vector<string>{err("RANGE")};
    }
    vector<string> lines;
    int count = 0;
    for (map<string, Piece>::const_iterator it = store.pieces.begin();
         it != store.pieces.end(); ++it) {
        const Piece &piece = it->second;
        if (piece.trow == row) {
            lines.push_back(piece_line(piece));
            count += 1;
        }
    }
    lines.push_back("END " + to_string(count));
    return lines;
}

vector<string> query_fit(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return vector<string>{err("ARGS")};
    }
    long long minimum = 0;
    if (!parse_int(tokens[2], minimum)) {
        return vector<string>{err("ARGS")};
    }
    vector<FitRow> rows;
    for (map<string, Piece>::const_iterator it = store.pieces.begin();
         it != store.pieces.end(); ++it) {
        int fit = compute_fit(store, it->second);
        if (fit >= minimum) {
            FitRow row;
            row.fit = fit;
            row.pid = it->second.pid;
            rows.push_back(row);
        }
    }
    sort(rows.begin(), rows.end(), fit_before);
    vector<string> lines;
    for (size_t index = 0; index < rows.size(); index += 1) {
        lines.push_back("PIECE " + rows[index].pid + " " + to_string(rows[index].fit));
    }
    lines.push_back("END " + to_string(rows.size()));
    return lines;
}

vector<string> query_slot(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 4) {
        return vector<string>{err("ARGS")};
    }
    long long row = 0;
    long long col = 0;
    if (!parse_int(tokens[2], row) || !parse_int(tokens[3], col)) {
        return vector<string>{err("ARGS")};
    }
    if (row < 0 || row >= store.rows || col < 0 || col >= store.cols) {
        return vector<string>{err("RANGE")};
    }
    string oid = store.occupant(static_cast<int>(row), static_cast<int>(col));
    if (oid.empty()) {
        return vector<string>{"SLOT " + to_string(row) + " " + to_string(col) + " -"};
    }
    return vector<string>{"SLOT " + to_string(row) + " " + to_string(col) + " " + oid};
}

}  // namespace

vector<string> cmd_list(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return vector<string>{err("ARGS")};
    }
    if (!store.initialized) {
        return vector<string>{err("NO_BOARD")};
    }
    const string &mode = tokens[1];
    if (mode != "ALL" && mode != "PLACED" && mode != "UNPLACED") {
        return vector<string>{err("MODE")};
    }
    vector<string> lines;
    int count = 0;
    for (map<string, Piece>::const_iterator it = store.pieces.begin();
         it != store.pieces.end(); ++it) {
        const Piece &piece = it->second;
        bool take = false;
        if (mode == "ALL") {
            take = true;
        } else if (mode == "PLACED") {
            take = piece.pr >= 0;
        } else {
            take = piece.pr < 0;
        }
        if (take) {
            lines.push_back(piece_line(piece));
            count += 1;
        }
    }
    lines.push_back("END " + to_string(count));
    return lines;
}

vector<string> cmd_query(Store &store, const vector<string> &tokens) {
    if (tokens.size() < 2) {
        return vector<string>{err("ARGS")};
    }
    if (!store.initialized) {
        return vector<string>{err("NO_BOARD")};
    }
    const string &mode = tokens[1];
    if (mode == "TONE") {
        return query_tone(store, tokens);
    }
    if (mode == "ROW") {
        return query_row(store, tokens);
    }
    if (mode == "FIT") {
        return query_fit(store, tokens);
    }
    if (mode == "SLOT") {
        return query_slot(store, tokens);
    }
    return vector<string>{err("MODE")};
}
