#include "app.hpp"

#include <iostream>

using namespace std;

void fail(const string& code) {
    cout << "ERR " << code << "\n";
}

bool mutation_allowed(const State& state, const vector<Operation>& ops) {
    if (!state.initialized) {
        fail("NO_INIT");
        return false;
    }
    if (static_cast<int>(ops.size()) >= LR_MAX_OPS) {
        fail("LIMIT");
        return false;
    }
    return true;
}

void do_init(State& state, vector<Operation>& ops, const vector<string>& tokens) {
    if (tokens.size() != 3) {
        fail("ARG");
        return;
    }
    long long budget = 0;
    long long cap = 0;
    if (!parse_uint(tokens[1], LR_MAX_INT, budget)
            || !parse_uint(tokens[2], LR_MAX_INT, cap)) {
        fail("ARG");
        return;
    }
    state.budget = budget;
    state.base_budget = budget;
    state.wage_cap = cap;
    state.initialized = true;
    reset_runtime(state);
    ops.clear();
    cout << "OK INIT budget=" << budget << " wage_cap=" << cap << "\n";
}

void do_team(State& state, vector<Operation>& ops, const vector<string>& tokens) {
    if (tokens.size() != 4) {
        fail("ARG");
        return;
    }
    long long team_value = 0;
    long long market_value = 0;
    if (!parse_uint(tokens[1], 999, team_value)
            || !parse_uint(tokens[3], 5, market_value)
            || market_value < 1 || !valid_name(tokens[2])) {
        fail("ARG");
        return;
    }
    if (!mutation_allowed(state, ops)) {
        return;
    }
    int team_id = static_cast<int>(team_value);
    int market = static_cast<int>(market_value);
    string error = create_team(state, team_id, tokens[2], market);
    if (!error.empty()) {
        fail(error);
        return;
    }
    Operation op;
    op.kind = "TEAM";
    op.p1 = team_id;
    op.p2 = market;
    op.name = tokens[2];
    record_op(ops, op);
    const Team& team = state.teams.at(team_id);
    cout << "OK TEAM id=" << team_id << " name=" << tokens[2]
         << " market=" << market << " fanbase=" << team.fanbase << "\n";
}

void do_sign(State& state, vector<Operation>& ops, const vector<string>& tokens) {
    if (tokens.size() != 7) {
        fail("ARG");
        return;
    }
    long long pid_value = 0;
    long long tid_value = 0;
    long long rating_value = 0;
    long long salary = 0;
    if (!parse_uint(tokens[1], 9999, pid_value)
            || !parse_uint(tokens[2], 999, tid_value)
            || !parse_uint(tokens[5], 100, rating_value)
            || !parse_uint(tokens[6], LR_MAX_INT, salary)
            || rating_value < 1 || !valid_name(tokens[3])
            || !valid_role(tokens[4])) {
        fail("ARG");
        return;
    }
    if (!mutation_allowed(state, ops)) {
        return;
    }
    int pid = static_cast<int>(pid_value);
    int tid = static_cast<int>(tid_value);
    int rating = static_cast<int>(rating_value);
    string error = sign_player(state, pid, tid, tokens[3], tokens[4], rating, salary);
    if (!error.empty()) {
        fail(error);
        return;
    }
    Operation op;
    op.kind = "SIGN";
    op.p1 = pid;
    op.p2 = tid;
    op.p3 = rating;
    op.name = tokens[3];
    op.role = tokens[4];
    op.amount = salary;
    record_op(ops, op);
    cout << "OK SIGN id=" << pid << " team=" << tid << " role=" << tokens[4]
         << " rating=" << rating << " salary=" << salary
         << " budget=" << state.budget << " wage_bill=" << state.wage_bill << "\n";
}

void do_match(State& state, vector<Operation>& ops, const vector<string>& tokens) {
    if (tokens.size() != 5) {
        fail("ARG");
        return;
    }
    long long home_value = 0;
    long long away_value = 0;
    long long hg_value = 0;
    long long ag_value = 0;
    if (!parse_uint(tokens[1], 999, home_value)
            || !parse_uint(tokens[2], 999, away_value)
            || !parse_uint(tokens[3], 99, hg_value)
            || !parse_uint(tokens[4], 99, ag_value)) {
        fail("ARG");
        return;
    }
    if (!mutation_allowed(state, ops)) {
        return;
    }
    int home = static_cast<int>(home_value);
    int away = static_cast<int>(away_value);
    int hg = static_cast<int>(hg_value);
    int ag = static_cast<int>(ag_value);
    long long revenue_before = state.revenue;
    string error = record_match(state, home, away, hg, ag);
    if (!error.empty()) {
        fail(error);
        return;
    }
    Operation op;
    op.kind = "MATCH";
    op.p1 = home;
    op.p2 = away;
    op.p3 = hg;
    op.p4 = ag;
    record_op(ops, op);
    long long revenue = state.revenue - revenue_before;
    cout << "OK MATCH home=" << home << " away=" << away
         << " score=" << hg << "-" << ag << " revenue=" << revenue
         << " budget=" << state.budget << "\n";
}

void do_update(State& state, vector<Operation>& ops, const vector<string>& tokens) {
    if (tokens.size() != 4) {
        fail("ARG");
        return;
    }
    long long pid_value = 0;
    long long rating_value = 0;
    long long salary = 0;
    if (!parse_uint(tokens[1], 9999, pid_value)
            || !parse_uint(tokens[2], 100, rating_value)
            || !parse_uint(tokens[3], LR_MAX_INT, salary)
            || rating_value < 1) {
        fail("ARG");
        return;
    }
    if (!mutation_allowed(state, ops)) {
        return;
    }
    int pid = static_cast<int>(pid_value);
    int rating = static_cast<int>(rating_value);
    string error = update_player(state, pid, rating, salary);
    if (!error.empty()) {
        fail(error);
        return;
    }
    Operation op;
    op.kind = "UPDATE";
    op.p1 = pid;
    op.p3 = rating;
    op.amount = salary;
    record_op(ops, op);
    cout << "OK UPDATE id=" << pid << " rating=" << rating
         << " salary=" << salary << " budget=" << state.budget
         << " wage_bill=" << state.wage_bill << "\n";
}

void do_release(State& state, vector<Operation>& ops, const vector<string>& tokens) {
    if (tokens.size() != 2) {
        fail("ARG");
        return;
    }
    long long pid_value = 0;
    if (!parse_uint(tokens[1], 9999, pid_value)) {
        fail("ARG");
        return;
    }
    if (!mutation_allowed(state, ops)) {
        return;
    }
    int pid = static_cast<int>(pid_value);
    string error = release_player(state, pid);
    if (!error.empty()) {
        fail(error);
        return;
    }
    Operation op;
    op.kind = "RELEASE";
    op.p1 = pid;
    record_op(ops, op);
    cout << "OK RELEASE id=" << pid << " budget=" << state.budget
         << " wage_bill=" << state.wage_bill << "\n";
}

void do_undo(State& state, vector<Operation>& ops, const vector<string>& tokens) {
    if (tokens.size() != 2) {
        fail("ARG");
        return;
    }
    long long count_value = 0;
    if (!parse_uint(tokens[1], LR_MAX_OPS, count_value) || count_value < 1) {
        fail("ARG");
        return;
    }
    int count = static_cast<int>(count_value);
    string error = undo(state, ops, count);
    if (!error.empty()) {
        fail(error);
        return;
    }
    cout << "OK UNDO n=" << count << " remaining=" << ops.size()
         << " budget=" << state.budget << "\n";
}

void do_query(State& state, const vector<string>& tokens) {
    if (!state.initialized) {
        fail("NO_INIT");
        return;
    }
    if (tokens.size() < 2) {
        fail("ARG");
        return;
    }
    string kind = tokens[1];
    if (kind == "TEAM") {
        if (tokens.size() != 3) {
            fail("ARG");
            return;
        }
        long long team_value = 0;
        if (!parse_uint(tokens[2], 999, team_value)) {
            fail("ARG");
            return;
        }
        vector<string> lines = query_team(state, static_cast<int>(team_value));
        if (lines.empty()) {
            fail("NOT_FOUND");
            return;
        }
        for (const string& line : lines) {
            cout << line << "\n";
        }
        return;
    }
    if (kind == "PLAYERS") {
        if (tokens.size() != 4) {
            fail("ARG");
            return;
        }
        int team_id = -1;
        if (tokens[2] != "ALL") {
            long long team_value = 0;
            if (!parse_uint(tokens[2], 999, team_value)) {
                fail("ARG");
                return;
            }
            team_id = static_cast<int>(team_value);
            if (!team_exists(state, team_id)) {
                fail("NOT_FOUND");
                return;
            }
        }
        string role;
        if (tokens[3] != "ALL") {
            if (!valid_role(tokens[3])) {
                fail("ARG");
                return;
            }
            role = tokens[3];
        }
        vector<string> lines = query_players(state, team_id, role);
        for (const string& line : lines) {
            cout << line << "\n";
        }
        return;
    }
    if (kind == "STANDINGS") {
        if (tokens.size() != 2) {
            fail("ARG");
            return;
        }
        vector<string> lines = query_standings(state);
        for (const string& line : lines) {
            cout << line << "\n";
        }
        return;
    }
    if (kind == "TOP") {
        if (tokens.size() != 3) {
            fail("ARG");
            return;
        }
        long long limit_value = 0;
        if (!parse_uint(tokens[2], 1000, limit_value)) {
            fail("ARG");
            return;
        }
        vector<string> lines = query_top(state, static_cast<int>(limit_value));
        for (const string& line : lines) {
            cout << line << "\n";
        }
        return;
    }
    fail("ARG");
}

void do_stats(const State& state) {
    if (!state.initialized) {
        fail("NO_INIT");
        return;
    }
    vector<string> lines = build_stats(state);
    for (const string& line : lines) {
        cout << line << "\n";
    }
}

bool execute(const vector<string>& tokens, State& state, vector<Operation>& ops) {
    string command = tokens[0];
    if (command == "QUIT") {
        if (tokens.size() != 1) {
            fail("ARG");
            return false;
        }
        return true;
    }
    if (command == "INIT") {
        do_init(state, ops, tokens);
    } else if (command == "TEAM") {
        do_team(state, ops, tokens);
    } else if (command == "SIGN") {
        do_sign(state, ops, tokens);
    } else if (command == "MATCH") {
        do_match(state, ops, tokens);
    } else if (command == "UPDATE") {
        do_update(state, ops, tokens);
    } else if (command == "RELEASE") {
        do_release(state, ops, tokens);
    } else if (command == "UNDO") {
        do_undo(state, ops, tokens);
    } else if (command == "QUERY") {
        do_query(state, tokens);
    } else if (command == "STATS") {
        if (tokens.size() != 1) {
            fail("ARG");
        } else {
            do_stats(state);
        }
    } else {
        fail("SYNTAX");
    }
    return false;
}

int main() {
    State state;
    vector<Operation> ops;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (execute(tokens, state, ops)) {
            break;
        }
    }
    return 0;
}
