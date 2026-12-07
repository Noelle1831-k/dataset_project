#include "app.hpp"

using namespace std;

string create_row(Store &store, History &history, const vector<string> &args) {
    int id = 0;
    int score = 0;
    string name;
    string city;
    if (!parse_id(args[0], id)) {
        return "ERR ID";
    }
    if (!validate_text(args[1], name) || !validate_text(args[3], city)) {
        return "ERR VALUE";
    }
    if (!parse_score(args[2], score)) {
        return "ERR SCORE";
    }
    Record existing;
    if (store.get(id, existing)) {
        return "ERR EXISTS";
    }
    Record record(id, name, score, city);
    if (!store.insert(record)) {
        return "ERR CAPACITY";
    }
    history.record(ActionKind::Create, record);
    return "OK CREATE " + to_string(id);
}

string update_row(Store &store, History &history, const vector<string> &args) {
    int id = 0;
    if (!parse_id(args[0], id)) {
        return "ERR ID";
    }
    string field = args[1];
    if (!valid_field(field)) {
        return "ERR FIELD";
    }
    Record current;
    if (!store.get(id, current)) {
        return "ERR NOT_FOUND";
    }
    int score = 0;
    string text;
    if (field == "score") {
        if (!parse_score(args[2], score)) {
            return "ERR SCORE";
        }
    } else if (!validate_text(args[2], text)) {
        return "ERR VALUE";
    }
    Record before = current.copy();
    if (field == "score") {
        current.score = score;
    } else if (field == "name") {
        current.name = text;
    } else {
        current.city = text;
    }
    store.replace(current);
    history.record(ActionKind::Update, before);
    return "OK UPDATE " + to_string(id);
}

string delete_row(Store &store, History &history, const vector<string> &args) {
    int id = 0;
    if (!parse_id(args[0], id)) {
        return "ERR ID";
    }
    Record current;
    if (!store.remove(id, current)) {
        return "ERR NOT_FOUND";
    }
    history.record(ActionKind::Delete, current);
    return "OK DELETE " + to_string(id);
}
