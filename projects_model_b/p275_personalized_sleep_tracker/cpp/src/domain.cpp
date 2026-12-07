#include "common.hpp"
using namespace std;
using namespace engine;

int engine::domDecodeHhmm(const string &text) {
    const int raw = static_cast<int>(lexDecodeInt(text));
    if (raw > 2359 || raw % 100 > 59) throw ProtoError("ERR RANGE");
    return (raw / 100) * 60 + raw % 100;
}

string engine::domEncodeHhmm(int minute) {
    string hh = to_string(minute / 60);
    string mm = to_string(minute % 60);
    if (hh.size() < 2) hh.insert(0, "0");
    if (mm.size() < 2) mm.insert(0, "0");
    return hh + mm;
}

int engine::domValidateDate(const string &text) {
    const int raw = static_cast<int>(lexDecodeInt(text));
    const int month = raw / 100 % 100;
    const int day = raw % 100;
    if (raw < 20000101 || raw > 21001231 || month < 1 || month > 12 || day < 1 || day > 31) {
        throw ProtoError("ERR RANGE");
    }
    return raw;
}

int engine::domDuration(int bed, int wake) { return (wake - bed + 1440) % 1440; }

int engine::domHabit(int caffeine, int exercise) {
    return max(0, min(100, 100 - 6 * caffeine + 4 * exercise));
}

int engine::domScore(const User &user) {
    const int duration = domDuration(user.bed, user.wake);
    const int durationScore = 100 - min(100, abs(duration - user.goal) / 2);
    const int habit = domHabit(user.caffeine, user.exercise);
    return (40 * durationScore + 30 * user.quality + 30 * habit) / 100;
}

string engine::domAdvice(const User &user) {
    const int duration = domDuration(user.bed, user.wake);
    if (abs(duration - user.goal) > 45) return "ADJUST_DURATION";
    if (user.caffeine >= 6) return "REDUCE_CAFFEINE";
    if (user.exercise < 3) return "MORE_EXERCISE";
    return "MAINTAIN";
}

User engine::domUser(const string &uid, int bed, int wake, int goal) {
    User user;
    user.uid = uid;
    user.bed = bed;
    user.wake = wake;
    user.goal = goal;
    return user;
}

Log engine::domLog(const string &uid, int date, int quality, int caffeine, int exercise) {
    Log entry;
    entry.uid = uid;
    entry.date = date;
    entry.quality = quality;
    entry.caffeine = caffeine;
    entry.exercise = exercise;
    return entry;
}
