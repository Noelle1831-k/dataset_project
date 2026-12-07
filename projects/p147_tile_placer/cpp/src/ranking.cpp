#include "app.hpp"

void build_mask(const Store &st, int pid, char letter, bool use_letter,
                vector<vector<bool> > &mask) {
    mask.assign(BOARD_SIZE, vector<bool>(BOARD_SIZE, false));
    for (int r = 0; r < BOARD_SIZE; r += 1) {
        for (int c = 0; c < BOARD_SIZE; c += 1) {
            if (st.owner(r, c) != pid) {
                mask[r][c] = true;
            } else if (use_letter && st.cell(r, c) != letter) {
                mask[r][c] = true;
            }
        }
    }
}

int component_size(const Store &st, int r, int c) {
    char letter = st.cell(r, c);
    int owner = st.owner(r, c);
    vector<vector<bool> > mask;
    build_mask(st, owner, letter, true, mask);
    vector<pair<int, int> > found;
    scan_component(st, r, c, mask, found);
    return static_cast<int>(found.size());
}

vector<vector<pair<int, int> > > components_of(const Store &st, int pid) {
    vector<vector<bool> > mask;
    build_mask(st, pid, '.', false, mask);
    vector<vector<pair<int, int> > > groups;
    for (int r = 0; r < BOARD_SIZE; r += 1) {
        for (int c = 0; c < BOARD_SIZE; c += 1) {
            if (mask[r][c]) {
                continue;
            }
            vector<pair<int, int> > found;
            scan_component(st, r, c, mask, found);
            groups.push_back(found);
        }
    }
    return groups;
}

int pattern_points(int size, int value) {
    int points = size * value;
    if (size >= 3) {
        points += size * 2;
    }
    return points;
}

string pattern_name(int size) {
    if (size >= 5) {
        return "CLUSTER";
    }
    if (size == 1) {
        return "SINGLE";
    } else if (size == 2) {
        return "PAIR";
    } else if (size == 3) {
        return "TRIO";
    } else if (size == 4) {
        return "QUAD";
    }
    return "SINGLE";
}

string cmd_pattern(Store &st, const vector<string> &args) {
    if (args.size() != 1) {
        return "ERR BAD_ARGS";
    }
    int pid = parse_pid(args[0]);
    if (!st.valid_pid(pid)) {
        return "ERR BAD_PID";
    }
    vector<vector<pair<int, int> > > groups = components_of(st, pid);
    string best_name = "NONE";
    int best_points = 0;
    int best_size = 0;
    bool has_best = false;
    for (size_t i = 0; i < groups.size(); i += 1) {
        int size = static_cast<int>(groups[i].size());
        int r = groups[i][0].first;
        int c = groups[i][0].second;
        char letter = st.cell(r, c);
        int value = letter - 'A' + 1;
        int points = pattern_points(size, value);
        string name = pattern_name(size);
        if (!has_best) {
            best_name = name;
            best_points = points;
            best_size = size;
            has_best = true;
            continue;
        }
        if (points > best_points) {
            best_name = name;
            best_points = points;
            best_size = size;
        } else if (points == best_points && size < best_size) {
            best_name = name;
            best_points = points;
            best_size = size;
        } else if (points == best_points && size == best_size && name < best_name) {
            best_name = name;
            best_points = points;
            best_size = size;
        }
    }
    return "PATTERN P" + to_string(pid) + " " + best_name + " "
        + to_string(best_points);
}

string cmd_rank(Store &st, const vector<string> &args) {
    if (!args.empty()) {
        return "ERR BAD_ARGS";
    }
    if (st.n_players == 0) {
        return "ERR NO_INIT";
    }
    vector<pair<int, int> > rows;
    for (int pid = 1; pid <= st.n_players; pid += 1) {
        rows.push_back(make_pair(st.scores[pid], pid));
    }
    sort(rows.begin(), rows.end(), [](const pair<int, int> &a, const pair<int, int> &b) {
        if (a.first != b.first) {
            return a.first > b.first;
        }
        return a.second < b.second;
    });
    string result = "RANK ";
    for (size_t i = 0; i < rows.size(); i += 1) {
        if (i > 0) {
            result += ",";
        }
        result += "P" + to_string(rows[i].second) + ":" + to_string(rows[i].first);
    }
    return result;
}
