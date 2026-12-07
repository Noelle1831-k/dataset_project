#include "app.hpp"

using namespace std;

static void handle_add(Store &store, History &history, const vector<string> &tokens) {
    if (tokens.size() != 5) {
        cout << "ERR SYNTAX\n";
        return;
    }
    string name = tokens[1];
    long long length = 0;
    int mask = 0;
    int flag = 0;
    bool length_ok = parse_int(tokens[2], length);
    bool classes_ok = parse_classes(tokens[3], mask);
    bool flag_ok = parse_flag(tokens[4], flag);
    if (!valid_name(name)) {
        cout << "ERR NAME\n";
    } else if (!length_ok || length < 4 || length > 128) {
        cout << "ERR LENGTH\n";
    } else if (!classes_ok) {
        cout << "ERR CLASSES\n";
    } else if (!flag_ok) {
        cout << "ERR FLAG\n";
    } else {
        string error = add_profile(store, history, name, static_cast<int>(length), mask, flag);
        cout << (error.empty() ? "OK ADD " + name : error) << "\n";
    }
}

static void handle_update(Store &store, History &history, const vector<string> &tokens) {
    if (tokens.size() != 5) {
        cout << "ERR SYNTAX\n";
        return;
    }
    string name = tokens[1];
    long long length = 0;
    int mask = 0;
    int flag = 0;
    bool length_ok = parse_int(tokens[2], length);
    bool classes_ok = parse_classes(tokens[3], mask);
    bool flag_ok = parse_flag(tokens[4], flag);
    if (!valid_name(name)) {
        cout << "ERR NAME\n";
    } else if (!length_ok || length < 4 || length > 128) {
        cout << "ERR LENGTH\n";
    } else if (!classes_ok) {
        cout << "ERR CLASSES\n";
    } else if (!flag_ok) {
        cout << "ERR FLAG\n";
    } else {
        string error = update_profile(store, history, name, static_cast<int>(length), mask, flag);
        cout << (error.empty() ? "OK UPDATE " + name : error) << "\n";
    }
}

static void handle_generate(Store &store, Stats &stats, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        cout << "ERR SYNTAX\n";
        return;
    }
    string name = tokens[1];
    long long count = 0;
    if (!valid_name(name)) {
        cout << "ERR NAME\n";
        return;
    }
    if (!parse_int(tokens[2], count) || count < 1 || count > 50) {
        cout << "ERR COUNT\n";
        return;
    }
    vector<string> passwords;
    string error = generate_passwords(store, name, static_cast<int>(count), stats, passwords);
    if (!error.empty()) {
        cout << error << "\n";
        return;
    }
    for (size_t index = 0; index < passwords.size(); index += 1) {
        cout << "PASS " << name << " " << passwords[index] << "\n";
    }
    cout << "OK GEN " << name << " " << count << "\n";
}

static void handle_list(Store &store, const vector<string> &tokens) {
    if (tokens.size() > 2) {
        cout << "ERR SYNTAX\n";
        return;
    }
    string mode = tokens.size() == 1 ? "all" : tokens[1];
    if (mode != "all" && mode != "u" && mode != "l" &&
        mode != "d" && mode != "s" && mode != "clean") {
        cout << "ERR ARG\n";
        return;
    }
    vector<Profile> items = query_filtered(store, mode);
    for (size_t index = 0; index < items.size(); index += 1) {
        cout << format_item(items[index]) << "\n";
    }
    cout << "OK LIST " << items.size() << "\n";
}

static void handle_rank(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        cout << "ERR SYNTAX\n";
        return;
    }
    long long limit = 0;
    if (!parse_int(tokens[1], limit) || limit < 1 || limit > MAX_PROFILES) {
        cout << "ERR COUNT\n";
        return;
    }
    vector<Profile> items = ranking_top(store, static_cast<int>(limit));
    for (size_t index = 0; index < items.size(); index += 1) {
        cout << "RANK " << index + 1 << " " << items[index].name << " "
             << ranking_capacity(items[index]) << "\n";
    }
    cout << "OK RANK " << items.size() << "\n";
}

static void handle_stats(Store &store, Stats &stats, const vector<string> &tokens) {
    if (tokens.size() != 1) {
        cout << "ERR SYNTAX\n";
        return;
    }
    long long mean = stats.total == 0 ? 0 : stats.total_length / stats.total;
    long long low = stats.max_score < 0 ? 0 : stats.min_score;
    long long high = stats.max_score < 0 ? 0 : stats.max_score;
    cout << "STATS profiles=" << store.profiles.size()
         << " generated=" << stats.total
         << " mean_len=" << mean
         << " median_len=" << stats_median_length(stats)
         << " min_score=" << low
         << " max_score=" << high << "\n";
}

static void handle_undo(Store &store, History &history, const vector<string> &tokens) {
    if (tokens.size() != 1) {
        cout << "ERR SYNTAX\n";
        return;
    }
    Snapshot snapshot;
    if (!history_undo(history, store, snapshot)) {
        cout << "ERR EMPTY\n";
    } else {
        cout << "UNDO " << snapshot.action << " " << snapshot.name << "\n";
    }
}

static bool dispatch(Store &store, History &history, Stats &stats, const string &line) {
    vector<string> tokens = tokenize_line(line);
    if (tokens.empty()) {
        return true;
    }
    string command = tokens[0];
    if (command == "QUIT") {
        if (tokens.size() != 1) {
            cout << "ERR SYNTAX\n";
            return true;
        }
        return false;
    }
    if (command == "SEED") {
        if (tokens.size() != 2) {
            cout << "ERR SYNTAX\n";
        } else {
            long long seed = 0;
            if (!parse_int(tokens[1], seed) || seed < 1 || seed > 2147483647LL) {
                cout << "ERR SEED\n";
            } else {
                store_reset_seed(store, static_cast<int>(seed));
                cout << "OK SEED " << seed << "\n";
            }
        }
    } else if (command == "ADD") {
        handle_add(store, history, tokens);
    } else if (command == "UPDATE") {
        handle_update(store, history, tokens);
    } else if (command == "DEL") {
        if (tokens.size() != 2) {
            cout << "ERR SYNTAX\n";
        } else if (!valid_name(tokens[1])) {
            cout << "ERR NAME\n";
        } else {
            string error = delete_profile(store, history, tokens[1]);
            cout << (error.empty() ? "OK DEL " + tokens[1] : error) << "\n";
        }
    } else if (command == "GEN") {
        handle_generate(store, stats, tokens);
    } else if (command == "CHECK") {
        if (tokens.size() != 2) {
            cout << "ERR SYNTAX\n";
        } else if (!valid_password(tokens[1])) {
            cout << "ERR PASSWORD\n";
        } else {
            PasswordInfo info = analyze_password(tokens[1]);
            cout << "CHECK " << info.score << " " << info.classes << " "
                 << info.unique << " " << info.ambiguous << "\n";
        }
    } else if (command == "LIST") {
        handle_list(store, tokens);
    } else if (command == "RANK") {
        handle_rank(store, tokens);
    } else if (command == "STATS") {
        handle_stats(store, stats, tokens);
    } else if (command == "UNDO") {
        handle_undo(store, history, tokens);
    } else {
        cout << "ERR UNKNOWN\n";
    }
    return true;
}

int main() {
    Store store;
    History history;
    Stats stats;
    store_init(store);
    history_init(history);
    stats_init(stats);
    string line;
    while (getline(cin, line)) {
        if (!dispatch(store, history, stats, line)) {
            break;
        }
    }
    return 0;
}
