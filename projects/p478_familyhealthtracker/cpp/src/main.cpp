#include "app.hpp"

using namespace std;

namespace fh {

static vector<string> run_report(Store &st, const vector<string> &parts) {
    if (parts.size() < 2) {
        return vector<string>{"ERR E_ARGS"};
    }
    const string &mode = parts[1];
    if (mode == "TOP") {
        if (parts.size() != 4) {
            return vector<string>{"ERR E_ARGS"};
        }
        if (!kind_valid(parts[2])) {
            return vector<string>{"ERR E_KIND"};
        }
        int limit = 0;
        if (!parse_int(parts[3], limit)) {
            return vector<string>{"ERR E_ARGS"};
        }
        if (limit < 1 || limit > 50) {
            return vector<string>{"ERR E_TOP"};
        }
        return top_report(st, parts[2], limit);
    }
    if (mode == "ALL") {
        if (parts.size() != 2) {
            return vector<string>{"ERR E_ARGS"};
        }
        return report_all(st);
    }
    if (parts.size() != 2) {
        return vector<string>{"ERR E_ARGS"};
    }
    if (!is_member_id(parts[1])) {
        return vector<string>{"ERR E_ID"};
    }
    return report_member(st, parts[1]);
}

static vector<string> dispatch(Store &st, const vector<string> &parts) {
    const string &command = parts[0];
    if (command == "MEMBER") {
        if (parts.size() < 2) {
            return vector<string>{"ERR E_ARGS"};
        }
        if (parts[1] == "ADD") {
            return vector<string>{member_add(st, parts)};
        }
        if (parts[1] == "SET") {
            return vector<string>{member_set(st, parts)};
        }
        if (parts[1] == "DEL") {
            return vector<string>{member_del(st, parts)};
        }
        return vector<string>{"ERR E_CMD"};
    }
    if (command == "VITAL") {
        return vector<string>{vital_add(st, parts)};
    }
    if (command == "GOAL") {
        return vector<string>{goal_set(st, parts)};
    }
    if (command == "EVENT") {
        return vector<string>{event_add(st, parts)};
    }
    if (command == "COMPLETE") {
        return vector<string>{event_complete(st, parts)};
    }
    if (command == "UNDO") {
        if (parts.size() != 1) {
            return vector<string>{"ERR E_ARGS"};
        }
        return vector<string>{undo_last(st)};
    }
    if (command == "REPORT") {
        return run_report(st, parts);
    }
    return vector<string>{"ERR E_CMD"};
}

}  // namespace fh

int main(void) {
    fh::Store st = fh::new_store();
    string line;
    while (getline(cin, line)) {
        if (fh::trim_text(line) == "QUIT") {
            break;
        }
        vector<string> parts = fh::tokenize(line);
        if (parts.empty()) {
            continue;
        }
        vector<string> output = fh::dispatch(st, parts);
        for (const string &text : output) {
            cout << text << '\n';
        }
    }
    return 0;
}
