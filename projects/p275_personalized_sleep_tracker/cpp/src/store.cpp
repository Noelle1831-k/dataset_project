#include "app.hpp"

using namespace std;

int Log::duration() const {
    return normDuration(bed, wake);
}

int User::indexOf(int lid) const {
    int index = 0;
    while (index < static_cast<int>(logs.size())) {
        if (logs[index].lid == lid) {
            return index;
        }
        index += 1;
    }
    return -1;
}

Log *User::findLog(int lid) {
    int index = indexOf(lid);
    if (index < 0) {
        return nullptr;
    }
    return &logs[index];
}

User *World::findUser(const string &uid) {
    map<string, User>::iterator it = users.find(uid);
    if (it == users.end()) {
        return nullptr;
    }
    return &it->second;
}

User *World::registerUser(const string &uid, const string &name, int target, int chrono) {
    User user;
    user.uid = uid;
    user.name = name;
    user.target = target;
    user.chrono = chrono;
    users[uid] = user;
    return findUser(uid);
}

int normDuration(int bed, int wake) {
    int span = wake - bed;
    if (span < 0) {
        span += 1440;
    }
    return span;
}

int chronoIdeal(int chrono) {
    return CHRONO_IDEAL[chrono];
}

Log copyLog(const Log &log) {
    return log;
}

int readField(const Log &log, int field) {
    if (field == FIELD_BED) {
        return log.bed;
    }
    if (field == FIELD_WAKE) {
        return log.wake;
    }
    if (field == FIELD_QUALITY) {
        return log.quality;
    }
    if (field == FIELD_CAFFEINE) {
        return log.caffeine;
    }
    if (field == FIELD_EXERCISE) {
        return log.exercise;
    }
    return -1;
}

void writeField(Log &log, int field, int value) {
    if (field == FIELD_BED) {
        log.bed = value;
    } else if (field == FIELD_WAKE) {
        log.wake = value;
    } else if (field == FIELD_QUALITY) {
        log.quality = value;
    } else if (field == FIELD_CAFFEINE) {
        log.caffeine = value;
    } else if (field == FIELD_EXERCISE) {
        log.exercise = value;
    }
}

int dateOrdinal(const string &date) {
    int year = 0;
    int month = 0;
    int day = 0;
    parseInt(date.substr(0, 4), year);
    parseInt(date.substr(5, 2), month);
    parseInt(date.substr(8, 2), day);
    if (month <= 2) {
        year -= 1;
    }
    int era = year / 400;
    int yoe = year - era * 400;
    int shifted = month > 2 ? month - 3 : month + 9;
    int doy = (153 * shifted + 2) / 5 + day - 1;
    int doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

int maxStreak(const User &user) {
    vector<int> days;
    for (size_t index = 0; index < user.logs.size(); index += 1) {
        if (user.logs[index].quality >= 60) {
            days.push_back(dateOrdinal(user.logs[index].date));
        }
    }
    sort(days.begin(), days.end());
    int best = 0;
    int run = 0;
    bool hasPrev = false;
    int prev = 0;
    for (size_t index = 0; index < days.size(); index += 1) {
        int day = days[index];
        if (hasPrev && day == prev) {
            continue;
        }
        if (hasPrev && day == prev + 1) {
            run += 1;
        } else {
            run = 1;
        }
        prev = day;
        hasPrev = true;
        if (run > best) {
            best = run;
        }
    }
    return best;
}
