#include "app.hpp"

#include <algorithm>

using namespace std;

namespace query {

string category_of(Store &store, const string &eid) {
    Exercise *exercise = storelib::find_exercise(store, eid);
    if (exercise == nullptr) {
        return "";
    }
    return exercise->category;
}

vector<Log> list_sessions(Store &store, const string &uid, const string &category, int &total) {
    vector<Log> chosen;
    total = 0;
    for (const Log &log : store.logs) {
        if (log.uid != uid) {
            continue;
        }
        if (category != "all" && category_of(store, log.eid) != category) {
            continue;
        }
        chosen.push_back(log);
        total += log.minutes;
    }
    sort(chosen.begin(), chosen.end(), [](const Log &left, const Log &right) {
        if (left.day != right.day) {
            return left.day > right.day;
        }
        if (left.eid != right.eid) {
            return left.eid < right.eid;
        }
        return left.minutes < right.minutes;
    });
    return chosen;
}

vector<Log> collect_for_user(Store &store, const string &uid) {
    vector<Log> result;
    for (const Log &log : store.logs) {
        if (log.uid == uid) {
            result.push_back(log);
        }
    }
    return result;
}

}
