#include "common.hpp"

using namespace std;
using namespace engine;

string engine::statusLine(Status status) {
    switch (status) {
    case Status::Syntax:
        return "ERR SYNTAX";
    case Status::BadArg:
        return "ERR ARG";
    case Status::Range:
        return "ERR RANGE";
    case Status::Exists:
        return "ERR EXISTS";
    case Status::NotFound:
        return "ERR NOT_FOUND";
    case Status::Limit:
        return "ERR LIMIT";
    case Status::Unknown:
        return "ERR UNKNOWN";
    case Status::Empty:
        return "ERR EMPTY";
    case Status::Ok:
        return "OK";
    }
    return "ERR ARG";
}

Activity engine::makeActivity(const string &ident, const string &category, i64 minutes) {
    Activity activity;
    activity.ident = ident;
    activity.category = category;
    activity.minutes = minutes;
    return activity;
}

int engine::compareText(const string &left, const string &right) {
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

int engine::directionFor(const string &order) {
    return order == "asc" ? 1 : -1;
}

string engine::canonicalRow(const Activity &activity) {
    return "ROW " + activity.ident + " " + activity.category + " "
        + to_string(activity.minutes);
}
