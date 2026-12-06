#include "app.hpp"

using namespace std;

int isqrt(int value) {
    if (value <= 0) {
        return 0;
    }
    int low = 0;
    int high = value;
    while (low < high) {
        int mid = (low + high + 1) / 2;
        if (mid * mid <= value) {
            low = mid;
        } else {
            high = mid - 1;
        }
    }
    return low;
}

AverageSet averages(const User &user) {
    AverageSet stats;
    stats.count = static_cast<int>(user.logs.size());
    if (stats.count == 0) {
        return stats;
    }
    int totalDur = 0;
    int totalQ = 0;
    int totalScore = 0;
    int totalBed = 0;
    for (size_t index = 0; index < user.logs.size(); index += 1) {
        totalDur += user.logs[index].duration();
        totalQ += user.logs[index].quality;
        totalScore += logScore(user, user.logs[index]);
        totalBed += user.logs[index].bed;
    }
    stats.avgDur = totalDur / stats.count;
    stats.avgQ = totalQ / stats.count;
    stats.avgScore = totalScore / stats.count;
    stats.avgBed = totalBed / stats.count;
    return stats;
}

int bedSpread(const User &user, int meanBed) {
    int count = static_cast<int>(user.logs.size());
    if (count == 0) {
        return 0;
    }
    int squares = 0;
    for (size_t index = 0; index < user.logs.size(); index += 1) {
        int delta = user.logs[index].bed - meanBed;
        squares += delta * delta;
    }
    return isqrt(squares / count);
}

const Log *bestLog(const User &user, int &bestScore) {
    const Log *best = nullptr;
    bestScore = -1;
    for (size_t index = 0; index < user.logs.size(); index += 1) {
        const Log &log = user.logs[index];
        int score = logScore(user, log);
        if (score > bestScore || (score == bestScore && best != nullptr && log.lid < best->lid)) {
            best = &log;
            bestScore = score;
        }
    }
    return best;
}

vector<Issue> recommendations(const User &user) {
    vector<Issue> issues;
    AverageSet stats = averages(user);
    if (stats.count == 0) {
        issues.push_back({"NODATA", 0});
        return issues;
    }
    int delta = stats.avgDur - user.target;
    if (abs(delta) > 60) {
        issues.push_back({"DURATION", delta});
    }
    int timing = bedDistance(stats.avgBed, chronoIdeal(user.chrono));
    if (timing > 60) {
        issues.push_back({"BEDTIME", stats.avgBed});
    }
    int totalCaf = 0;
    int totalEx = 0;
    for (size_t index = 0; index < user.logs.size(); index += 1) {
        totalCaf += user.logs[index].caffeine;
        totalEx += user.logs[index].exercise;
    }
    int avgCaf = totalCaf / stats.count;
    int avgEx = totalEx / stats.count;
    if (avgCaf > 150) {
        issues.push_back({"CAFFEINE", avgCaf});
    }
    if (avgEx < 30) {
        issues.push_back({"EXERCISE", avgEx});
    }
    if (stats.avgQ < 65) {
        issues.push_back({"QUALITY", stats.avgQ});
    }
    if (issues.empty()) {
        issues.push_back({"OPTIMAL", stats.avgScore});
    }
    return issues;
}

void handleStats(World &world, const vector<string> &toks) {
    if (toks.size() != 2) {
        cout << "ERR SYNTAX\n";
        return;
    }
    User *user = world.findUser(toks[1]);
    if (user == nullptr) {
        cout << "ERR NOENT\n";
        return;
    }
    AverageSet stats = averages(*user);
    if (stats.count == 0) {
        cout << "STAT " << user->uid << " 0 0 0 0 0 0 -1 0\n";
        return;
    }
    int spread = bedSpread(*user, stats.avgBed);
    int streak = maxStreak(*user);
    int bestScore = 0;
    const Log *best = bestLog(*user, bestScore);
    cout << "STAT " << user->uid << " " << stats.count << " " << stats.avgDur << " "
         << stats.avgQ << " " << stats.avgScore << " " << spread << " " << streak
         << " " << best->lid << " " << bestScore << "\n";
}

void handleRec(World &world, const vector<string> &toks) {
    if (toks.size() != 2) {
        cout << "ERR SYNTAX\n";
        return;
    }
    User *user = world.findUser(toks[1]);
    if (user == nullptr) {
        cout << "ERR NOENT\n";
        return;
    }
    vector<Issue> issues = recommendations(*user);
    for (size_t index = 0; index < issues.size(); index += 1) {
        cout << "REC " << user->uid << " " << issues[index].code << " "
             << issues[index].value << "\n";
    }
    cout << "END " << issues.size() << "\n";
}
