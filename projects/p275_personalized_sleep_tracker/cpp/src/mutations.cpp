#include "app.hpp"

using namespace std;

namespace {

void err(const string &code) {
    cout << "ERR " << code << "\n";
}

bool inRange(int field, int value) {
    if (field == FIELD_BED || field == FIELD_WAKE) {
        return value >= 0 && value <= 1439;
    }
    if (field == FIELD_QUALITY) {
        return value >= 1 && value <= 100;
    }
    if (field == FIELD_CAFFEINE) {
        return value >= 0 && value <= 600;
    }
    if (field == FIELD_EXERCISE) {
        return value >= 0 && value <= 240;
    }
    return false;
}

} // namespace

void handleUser(World &world, const vector<string> &toks) {
    if (toks.size() != 5) {
        err("SYNTAX");
        return;
    }
    string uid;
    if (!parseUid(toks[1], uid)) {
        err("ARGS");
        return;
    }
    string name;
    if (!parseName(toks[2], name)) {
        err("ARGS");
        return;
    }
    int target = 0;
    if (!parseInt(toks[3], target)) {
        err("SYNTAX");
        return;
    }
    if (target < 240 || target > 600) {
        err("DOMAIN");
        return;
    }
    int chrono = 0;
    if (!parseChrono(toks[4], chrono)) {
        err("ARGS");
        return;
    }
    if (world.findUser(uid) != nullptr) {
        err("EXISTS");
        return;
    }
    world.registerUser(uid, name, target, chrono);
    cout << "OK USER " << uid << "\n";
}

void handleLog(World &world, const vector<string> &toks) {
    if (toks.size() != 9) {
        err("SYNTAX");
        return;
    }
    User *user = world.findUser(toks[1]);
    if (user == nullptr) {
        err("NOENT");
        return;
    }
    int lid = 0;
    if (!parseInt(toks[2], lid)) {
        err("SYNTAX");
        return;
    }
    if (lid < 1 || lid > 99999) {
        err("DOMAIN");
        return;
    }
    string date;
    if (!parseDate(toks[3], date)) {
        err("ARGS");
        return;
    }
    int nums[5];
    for (int index = 0; index < 5; index += 1) {
        if (!parseInt(toks[index + 4], nums[index])) {
            err("SYNTAX");
            return;
        }
    }
    int bed = nums[0];
    int wake = nums[1];
    int quality = nums[2];
    int caffeine = nums[3];
    int exercise = nums[4];
    int dur = normDuration(bed, wake);
    bool valid = bed >= 0 && bed <= 1439 && wake >= 0 && wake <= 1439;
    valid = valid && dur >= MIN_DURATION && dur <= MAX_DURATION;
    valid = valid && quality >= 1 && quality <= 100;
    valid = valid && caffeine >= 0 && caffeine <= 600;
    valid = valid && exercise >= 0 && exercise <= 240;
    if (!valid) {
        err("DOMAIN");
        return;
    }
    if (user->findLog(lid) != nullptr) {
        err("EXISTS");
        return;
    }
    if (static_cast<int>(user->logs.size()) >= MAX_LOGS) {
        err("FULL");
        return;
    }
    Log log;
    log.lid = lid;
    log.date = date;
    log.bed = bed;
    log.wake = wake;
    log.quality = quality;
    log.caffeine = caffeine;
    log.exercise = exercise;
    user->logs.push_back(log);
    Action action;
    action.kind = KIND_CREATE;
    action.lid = lid;
    recordAction(*user, action);
    cout << "OK LOG " << user->uid << " " << lid << "\n";
}

void handleUpd(World &world, const vector<string> &toks) {
    if (toks.size() != 5) {
        err("SYNTAX");
        return;
    }
    User *user = world.findUser(toks[1]);
    if (user == nullptr) {
        err("NOENT");
        return;
    }
    int lid = 0;
    if (!parseInt(toks[2], lid)) {
        err("SYNTAX");
        return;
    }
    int field = 0;
    if (!parseField(toks[3], field)) {
        err("ARGS");
        return;
    }
    Log *log = user->findLog(lid);
    if (log == nullptr) {
        err("NOENT");
        return;
    }
    Action action;
    action.kind = KIND_UPDATE;
    action.lid = lid;
    action.field = field;
    action.hasSnap = true;
    action.snap = copyLog(*log);
    if (field == FIELD_DATE) {
        string date;
        if (!parseDate(toks[4], date)) {
            err("ARGS");
            return;
        }
        log->date = date;
    } else {
        int value = 0;
        if (!parseInt(toks[4], value)) {
            err("SYNTAX");
            return;
        }
        if (!inRange(field, value)) {
            err("DOMAIN");
            return;
        }
        int old = readField(*log, field);
        writeField(*log, field, value);
        int dur = log->duration();
        if ((field == FIELD_BED || field == FIELD_WAKE) &&
            (dur < MIN_DURATION || dur > MAX_DURATION)) {
            writeField(*log, field, old);
            err("DOMAIN");
            return;
        }
    }
    recordAction(*user, action);
    cout << "OK UPD " << user->uid << " " << lid << "\n";
}

void handleDel(World &world, const vector<string> &toks) {
    if (toks.size() != 3) {
        err("SYNTAX");
        return;
    }
    User *user = world.findUser(toks[1]);
    if (user == nullptr) {
        err("NOENT");
        return;
    }
    int lid = 0;
    if (!parseInt(toks[2], lid)) {
        err("SYNTAX");
        return;
    }
    int index = user->indexOf(lid);
    if (index < 0) {
        err("NOENT");
        return;
    }
    Action action;
    action.kind = KIND_DELETE;
    action.lid = lid;
    action.hasSnap = true;
    action.snap = copyLog(user->logs[index]);
    user->logs.erase(user->logs.begin() + index);
    recordAction(*user, action);
    cout << "OK DEL " << user->uid << " " << lid << "\n";
}
