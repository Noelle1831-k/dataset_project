#include "app.hpp"

using namespace std;

void cmd_list(Engine &engine, const vector<string> &tokens,
              vector<string> &out) {
    if (tokens.size() < 2) {
        out.push_back("ERR SYNTAX");
        return;
    }
    if (tokens[1] == "events") {
        list_events(engine, tokens, out);
    } else if (tokens[1] == "alerts") {
        list_alerts(engine, tokens, out);
    } else {
        out.push_back("ERR SYNTAX");
    }
}

void list_events(Engine &engine, const vector<string> &tokens,
                 vector<string> &out) {
    if (tokens.size() != 5) {
        out.push_back("ERR SYNTAX");
        return;
    }
    long long low = 0;
    long long high = 0;
    bool ok = parse_integer(tokens[2], 0, 1000000000, low);
    ok = parse_integer(tokens[3], 0, 1000000000, high) && ok;
    if (!ok) {
        out.push_back("ERR ARG");
        return;
    }
    if (low > high) {
        out.push_back("ERR RANGE");
        return;
    }
    bool filter_deny = false;
    bool has_action = false;
    if (tokens[4] != "*") {
        if (!parse_action_token(tokens[4], filter_deny)) {
            out.push_back("ERR ARG");
            return;
        }
        has_action = true;
    }
    vector<size_t> selected;
    for (size_t index = 0; index < engine.events.size(); index += 1) {
        const Event &event = engine.events[index];
        if (event.bytes < low || event.bytes > high) {
            continue;
        }
        if (has_action && event.deny != filter_deny) {
            continue;
        }
        selected.push_back(index);
    }
    out.push_back("OK EVENTS " + to_string(selected.size()));
    for (size_t position : selected) {
        const Event &event = engine.events[position];
        string action = event.deny ? "deny" : "allow";
        out.push_back("E " + event.id + " " + event.src + " " + event.dst +
                      " " + to_string(event.port) + " " +
                      to_string(event.bytes) + " " + action);
    }
}

void list_alerts(Engine &engine, const vector<string> &tokens,
                 vector<string> &out) {
    if (tokens.size() != 3) {
        out.push_back("ERR SYNTAX");
        return;
    }
    if (tokens[2] != "all" && tokens[2] != "pending") {
        out.push_back("ERR ARG");
        return;
    }
    vector<size_t> selected;
    for (size_t index = 0; index < engine.alerts.size(); index += 1) {
        if (tokens[2] == "pending" && engine.alerts[index].acked) {
            continue;
        }
        selected.push_back(index);
    }
    out.push_back("OK ALERTS " + to_string(selected.size()));
    for (size_t position : selected) {
        const Alert &alert = engine.alerts[position];
        string status = alert.acked ? "acked" : "pending";
        out.push_back("A " + alert.id + " " + alert.event_id + " " +
                      alert.rule_id + " " + to_string(alert.severity) + " " +
                      to_string(alert.bytes) + " " + status);
    }
}
