#include "app.hpp"

using namespace std;

bool rule_matches(const Rule &rule, const Event &event) {
    if (rule.pattern == "*") {
        return true;
    }
    return event.src.find(rule.pattern) != string::npos;
}

void cmd_event(Engine &engine, const vector<string> &tokens,
               vector<string> &out) {
    if (tokens.size() != 7) {
        out.push_back("ERR SYNTAX");
        return;
    }
    string event_id;
    string src;
    string dst;
    long long port = 0;
    long long byte_count = 0;
    bool deny = false;
    bool ok = parse_ident_token(tokens[1], event_id);
    ok = parse_ident_token(tokens[2], src) && ok;
    ok = parse_ident_token(tokens[3], dst) && ok;
    ok = parse_integer(tokens[4], 0, 65535, port) && ok;
    ok = parse_integer(tokens[5], 1, 1000000000, byte_count) && ok;
    ok = parse_action_token(tokens[6], deny) && ok;
    if (!ok) {
        out.push_back("ERR ARG");
        return;
    }
    Event event{event_id, src, dst, port, byte_count, deny};
    size_t index = engine.find_event(event_id);
    if (index < engine.events.size()) {
        if (!record_event_update(engine, index, engine.events[index])) {
            out.push_back("ERR CAPACITY");
            return;
        }
        engine.events[index] = event;
    } else {
        if (!engine.event_capacity()) {
            out.push_back("ERR CAPACITY");
            return;
        }
        if (!record_event_add(engine, engine.events.size())) {
            out.push_back("ERR CAPACITY");
            return;
        }
        engine.events.push_back(event);
    }
    out.push_back("OK EVENT " + event_id);
}

void cmd_rule(Engine &engine, const vector<string> &tokens,
              vector<string> &out) {
    if (tokens.size() != 5) {
        out.push_back("ERR SYNTAX");
        return;
    }
    string rule_id;
    string pattern;
    long long severity = 0;
    long long threshold = 0;
    bool ok = parse_ident_token(tokens[1], rule_id);
    ok = parse_ident_token(tokens[2], pattern) && ok;
    ok = parse_integer(tokens[3], 1, 5, severity) && ok;
    ok = parse_integer(tokens[4], 1, 1000000000, threshold) && ok;
    if (!ok) {
        out.push_back("ERR ARG");
        return;
    }
    if (engine.find_rule(rule_id) < engine.rules.size()) {
        out.push_back("ERR DUPLICATE");
        return;
    }
    if (!engine.rule_capacity()) {
        out.push_back("ERR CAPACITY");
        return;
    }
    if (!record_rule_add(engine, engine.rules.size())) {
        out.push_back("ERR CAPACITY");
        return;
    }
    Rule rule{rule_id, pattern, static_cast<int>(severity), threshold};
    engine.rules.push_back(rule);
    out.push_back("OK RULE " + rule_id);
}

void cmd_scan(Engine &engine, const vector<string> &tokens,
              vector<string> &out) {
    if (tokens.size() != 1) {
        out.push_back("ERR SYNTAX");
        return;
    }
    set<pair<string, string>> known;
    for (const Alert &alert : engine.alerts) {
        known.insert(make_pair(alert.event_id, alert.rule_id));
    }
    vector<pair<size_t, size_t>> pairs;
    for (size_t event_index = 0; event_index < engine.events.size();
         event_index += 1) {
        for (size_t rule_index = 0; rule_index < engine.rules.size();
             rule_index += 1) {
            const Event &event = engine.events[event_index];
            const Rule &rule = engine.rules[rule_index];
            if (known.count(make_pair(event.id, rule.id)) > 0) {
                continue;
            }
            if (rule_matches(rule, event) && event.bytes >= rule.threshold) {
                pairs.push_back(make_pair(event_index, rule_index));
            }
        }
    }
    if (engine.alerts.size() + pairs.size() > MAX_ALERTS) {
        out.push_back("ERR CAPACITY");
        return;
    }
    if (!record_scan(engine, engine.alerts.size())) {
        out.push_back("ERR CAPACITY");
        return;
    }
    for (const pair<size_t, size_t> &pair : pairs) {
        const Event &event = engine.events[pair.first];
        const Rule &rule = engine.rules[pair.second];
        Alert alert{
            "A" + to_string(engine.next_alert),
            event.id,
            rule.id,
            rule.severity,
            event.bytes,
            false,
        };
        engine.alerts.push_back(alert);
        engine.next_alert += 1;
    }
    out.push_back("OK SCAN " + to_string(pairs.size()));
}

void cmd_ack(Engine &engine, const vector<string> &tokens,
             vector<string> &out) {
    if (tokens.size() != 2) {
        out.push_back("ERR SYNTAX");
        return;
    }
    string alert_id;
    if (!parse_ident_token(tokens[1], alert_id)) {
        out.push_back("ERR ARG");
        return;
    }
    size_t index = engine.find_alert(alert_id);
    if (index >= engine.alerts.size()) {
        out.push_back("ERR NOT_FOUND");
        return;
    }
    if (engine.alerts[index].acked) {
        out.push_back("ERR ALREADY_ACKED");
        return;
    }
    if (!record_ack(engine, index)) {
        out.push_back("ERR CAPACITY");
        return;
    }
    engine.alerts[index].acked = true;
    out.push_back("OK ACK " + alert_id);
}
