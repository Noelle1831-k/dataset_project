#include "app.hpp"

bool comes_before(const User &left, const User &right, int skill) {
    if (left.scores[skill] != right.scores[skill]) {
        return left.scores[skill] > right.scores[skill];
    }
    if (left.xp != right.xp) {
        return left.xp > right.xp;
    }
    return left.uid < right.uid;
}

vector<User> order_users(const Store &store, int skill) {
    vector<User> ordered = sorted_users(store);
    int pos = 1;
    while (pos < static_cast<int>(ordered.size())) {
        User item = ordered[pos];
        int scan = pos - 1;
        while (scan >= 0 && comes_before(item, ordered[scan], skill)) {
            ordered[scan + 1] = ordered[scan];
            scan -= 1;
        }
        ordered[scan + 1] = item;
        pos += 1;
    }
    return ordered;
}

vector<User> top_users(const Store &store, int skill, int limit) {
    vector<User> ordered = order_users(store, skill);
    if (static_cast<int>(ordered.size()) <= limit) {
        return ordered;
    }
    vector<User> trimmed;
    int taken = 0;
    for (const User &user : ordered) {
        if (taken >= limit) {
            break;
        }
        trimmed.push_back(user);
        taken += 1;
    }
    return trimmed;
}

string format_rank(int rank, const User &user, int skill) {
    string line = "RANK ";
    line += to_string(rank);
    line += " " + user.uid;
    line += " " + user.name;
    line += " " + to_string(user.scores[skill]);
    line += " " + to_string(user.xp);
    return line;
}
