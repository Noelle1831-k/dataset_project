#include "app.hpp"

using namespace std;

namespace {

string lower_text(const string &text) {
    string result = "";
    for (int i = 0; i < (int)text.size(); i++) {
        char ch = text[i];
        if (ch >= 'A' && ch <= 'Z') {
            ch = (char)(ch - 'A' + 'a');
        }
        result.push_back(ch);
    }
    return result;
}

}  // namespace

WindowCheck window_from(const vector<string> &tokens, int at) {
    WindowCheck check;
    check.ok = false;
    check.start = 0;
    check.end = 0;
    int start_value = 0;
    int end_value = 0;
    bool start_ok = parse_int(tokens[at], start_value);
    bool end_ok = parse_int(tokens[at + 1], end_value);
    if (!start_ok || !end_ok
        || !in_range(start_value, 0, CLOCK_MAX - 1)
        || !in_range(end_value, 1, CLOCK_MAX)) {
        check.error = "ERR BAD_ARG";
        return check;
    }
    if (start_value >= end_value) {
        check.error = "ERR BAD_WINDOW";
        return check;
    }
    check.ok = true;
    check.start = start_value;
    check.end = end_value;
    return check;
}

string apply_add(Store &store, History &history,
                 const vector<string> &tokens) {
    if (tokens.size() != 6) {
        return "ERR BAD_ARG";
    }
    const string &pid = tokens[1];
    if (!valid_id(pid)) {
        return "ERR BAD_ID";
    }
    string sport = normalize_sport(tokens[2]);
    if (!valid_sport(sport)) {
        return "ERR BAD_SPORT";
    }
    int skill = 0;
    if (!parse_int(tokens[3], skill) || !in_range(skill, SKILL_LOW, SKILL_HIGH)) {
        return "ERR BAD_ARG";
    }
    WindowCheck check = window_from(tokens, 4);
    if (!check.ok) {
        return check.error;
    }
    if (store.find(pid) != nullptr) {
        return "ERR DUP_ID";
    }
    Player *player = store.add_player(pid, sport, skill, check.start, check.end);
    if (player == nullptr) {
        return "ERR CAPACITY";
    }
    Entry entry("ADD");
    entry.pid = pid;
    history.push(entry);
    return "OK ADDED " + pid;
}

string apply_update(Store &store, History &history,
                    const vector<string> &tokens) {
    if (tokens.size() < 4) {
        return "ERR BAD_ARG";
    }
    const string &pid = tokens[1];
    Player *player = store.find(pid);
    if (player == nullptr) {
        if (!valid_id(pid)) {
            return "ERR BAD_ID";
        }
        return "ERR NO_ID";
    }
    string field = lower_text(tokens[2]);
    Entry entry("UPDATE");
    entry.pid = pid;
    if (field == "skill") {
        if (tokens.size() != 4) {
            return "ERR BAD_ARG";
        }
        int value = 0;
        if (!parse_int(tokens[3], value) || !in_range(value, SKILL_LOW, SKILL_HIGH)) {
            return "ERR BAD_ARG";
        }
        entry.field = "skill";
        entry.old_int = player->skill;
        player->skill = value;
    } else if (field == "sport") {
        if (tokens.size() != 4) {
            return "ERR BAD_ARG";
        }
        string sport = normalize_sport(tokens[3]);
        if (!valid_sport(sport)) {
            return "ERR BAD_SPORT";
        }
        entry.field = "sport";
        entry.old_str = player->sport;
        player->sport = sport;
    } else if (field == "window") {
        if (tokens.size() != 5) {
            return "ERR BAD_ARG";
        }
        WindowCheck check = window_from(tokens, 3);
        if (!check.ok) {
            return check.error;
        }
        entry.field = "window";
        entry.old_start = player->start;
        entry.old_end = player->end;
        player->start = check.start;
        player->end = check.end;
    } else {
        return "ERR BAD_FIELD";
    }
    history.push(entry);
    return "OK UPDATED " + pid + " " + field;
}

string apply_delete(Store &store, History &history,
                    const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return "ERR BAD_ARG";
    }
    const string &pid = tokens[1];
    if (!valid_id(pid)) {
        return "ERR BAD_ID";
    }
    Player *player = store.find(pid);
    if (player == nullptr) {
        return "ERR NO_ID";
    }
    Entry entry("DEL");
    entry.pid = pid;
    entry.old_str = player->sport;
    entry.old_int = player->skill;
    entry.old_start = player->start;
    entry.old_end = player->end;
    history.push(entry);
    int cancelled = store.remove_player(pid);
    return "OK DELETED " + pid + " " + to_string(cancelled);
}

string apply_book(Store &store, History &history,
                  const vector<string> &tokens) {
    if (tokens.size() != 5) {
        return "ERR BAD_ARG";
    }
    const string &first = tokens[1];
    const string &second = tokens[2];
    if (!valid_id(first) || !valid_id(second)) {
        return "ERR BAD_ID";
    }
    if (first == second) {
        return "ERR SAME_ID";
    }
    WindowCheck check = window_from(tokens, 3);
    if (!check.ok) {
        return check.error;
    }
    Player *player_a = store.find(first);
    if (player_a == nullptr) {
        return "ERR NO_ID";
    }
    Player *player_b = store.find(second);
    if (player_b == nullptr) {
        return "ERR NO_ID";
    }
    if (player_a->sport != player_b->sport) {
        return "ERR SPORT_MISMATCH";
    }
    if (!player_a->covers(check.start, check.end)
        || !player_b->covers(check.start, check.end)) {
        return "ERR AVAILABILITY";
    }
    for (int i = 0; i < (int)store.sessions.size(); i++) {
        const Session &session = store.sessions[i];
        if (!session.touches(first) && !session.touches(second)) {
            continue;
        }
        if (session.clashes(check.start, check.end)) {
            return "ERR CONFLICT";
        }
    }
    if ((int)store.sessions.size() >= MAX_SESSIONS) {
        return "ERR CAPACITY";
    }
    int sid = store.add_session(first, second, check.start, check.end);
    if (sid < 0) {
        return "ERR CAPACITY";
    }
    player_a->games += 1;
    player_b->games += 1;
    Entry entry("BOOK");
    entry.sid = sid;
    entry.pid = first;
    entry.other = second;
    history.push(entry);
    return "OK BOOKED " + to_string(sid);
}
