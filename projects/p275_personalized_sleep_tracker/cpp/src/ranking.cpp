#include "app.hpp"

using namespace std;

int bedDistance(int bed, int ideal) {
    int dist = abs(bed - ideal);
    if (dist > 720) {
        dist = 1440 - dist;
    }
    return dist;
}

int logScore(const User &user, const Log &log) {
    int dev = abs(log.duration() - user.target);
    int durScore = clampValue(100 - (dev * 100) / 240, 0, 100);
    int timing = bedDistance(log.bed, chronoIdeal(user.chrono));
    int timScore = clampValue(100 - (timing * 100) / 180, 0, 100);
    int base = (durScore * 4 + timScore * 2 + log.quality * 4) / 10;
    int bonus = min(log.exercise / 16, 10);
    int penalty = min(log.caffeine / 20, 15);
    return clampValue(base + bonus - penalty, 0, 100);
}

int userAverage(const User &user) {
    if (user.logs.empty()) {
        return 0;
    }
    int total = 0;
    for (size_t index = 0; index < user.logs.size(); index += 1) {
        total += logScore(user, user.logs[index]);
    }
    return total / static_cast<int>(user.logs.size());
}

vector<const User *> rankedUsers(const World &world) {
    vector<const User *> users;
    for (map<string, User>::const_iterator it = world.users.begin(); it != world.users.end(); ++it) {
        if (!it->second.logs.empty()) {
            users.push_back(&it->second);
        }
    }
    sort(users.begin(), users.end(), [](const User *left, const User *right) {
        if (left->uid < right->uid) {
            return true;
        }
        if (left->uid > right->uid) {
            return false;
        }
        return false;
    });
    sort(users.begin(), users.end(), [](const User *left, const User *right) {
        int gap = userAverage(*right) - userAverage(*left);
        if (gap != 0) {
            return gap < 0;
        }
        return maxStreak(*right) < maxStreak(*left);
    });
    return users;
}

void handleRank(World &world, const vector<string> &toks) {
    if (toks.size() != 2) {
        cout << "ERR SYNTAX\n";
        return;
    }
    int limit = 0;
    if (!parseInt(toks[1], limit)) {
        cout << "ERR SYNTAX\n";
        return;
    }
    if (limit < 1 || limit > 50) {
        cout << "ERR DOMAIN\n";
        return;
    }
    vector<const User *> users = rankedUsers(world);
    int shown = 0;
    while (shown < static_cast<int>(users.size()) && shown < limit) {
        const User *user = users[shown];
        cout << "RANK " << (shown + 1) << " " << user->uid << " "
             << userAverage(*user) << " " << user->logs.size() << "\n";
        shown += 1;
    }
    cout << "END " << shown << "\n";
}
