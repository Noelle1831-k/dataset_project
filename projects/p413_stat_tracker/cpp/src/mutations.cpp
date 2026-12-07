#include "app.hpp"

using namespace std;

struct Metrics {
    long long goals;
    long long assists;
    long long saves;
};

static Metrics read_metrics(const vector<string> &args, size_t offset) {
    if (args.size() != offset + 3) {
        throw InputError("ERR SYNTAX");
    }
    Metrics values;
    values.goals = parse_int(args[offset], 0, kMaxMetric);
    values.assists = parse_int(args[offset + 1], 0, kMaxMetric);
    values.saves = parse_int(args[offset + 2], 0, kMaxMetric);
    return values;
}

string add_player(Store &store, History &history, const vector<string> &args) {
    if (args.size() != 5) {
        throw InputError("ERR SYNTAX");
    }
    int player_id = static_cast<int>(parse_int(args[0], 1, kMaxId));
    if (!valid_name(args[1])) {
        throw InputError("ERR ARG");
    }
    Metrics values = read_metrics(args, 2);
    if (store.has(player_id)) {
        throw InputError("ERR DUP");
    }
    history.record(store.snapshot());
    store.add(player_id, args[1], values.goals, values.assists, values.saves);
    return "OK ADD " + to_string(player_id);
}

string update_player(Store &store, History &history, const vector<string> &args) {
    if (args.size() != 4) {
        throw InputError("ERR SYNTAX");
    }
    int player_id = static_cast<int>(parse_int(args[0], 1, kMaxId));
    Metrics values = read_metrics(args, 1);
    if (!store.has(player_id)) {
        throw InputError("ERR ID");
    }
    history.record(store.snapshot());
    store.update(player_id, values.goals, values.assists, values.saves);
    return "OK UPDATE " + to_string(player_id);
}

string delete_player(Store &store, History &history, const vector<string> &args) {
    if (args.size() != 1) {
        throw InputError("ERR SYNTAX");
    }
    int player_id = static_cast<int>(parse_int(args[0], 1, kMaxId));
    if (!store.has(player_id)) {
        throw InputError("ERR ID");
    }
    history.record(store.snapshot());
    store.remove(player_id);
    return "OK DEL " + to_string(player_id);
}

string reset_state(Store &store, History &history, const vector<string> &args) {
    if (!args.empty()) {
        throw InputError("ERR SYNTAX");
    }
    store.reset();
    history.clear();
    return "OK INIT";
}

string perform_undo(Store &store, History &history, const vector<string> &args) {
    if (!args.empty()) {
        throw InputError("ERR SYNTAX");
    }
    vector<Player> snapshot;
    if (!history.undo(snapshot)) {
        throw InputError("ERR UNDO");
    }
    store.restore(snapshot);
    return "OK UNDO";
}
