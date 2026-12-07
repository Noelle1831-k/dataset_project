#include "app.hpp"
#include <iostream>

using namespace std;

static string join_lines(const vector<string> &lines) {
    string text = "";
    for (size_t i = 0; i < lines.size(); i += 1) {
        if (i > 0) {
            text += "\n";
        }
        text += lines[i];
    }
    return text;
}

static string handle_add(Engine &engine, const vector<string> &args) {
    Record rec;
    string err = "";
    if (!create_offer(engine.store, args, &rec, &err)) {
        return "ERR " + err;
    }
    engine.history.record(rec);
    return "OK ADD " + args[0];
}

static string handle_offer(Engine &engine, const vector<string> &args) {
    Record rec;
    string err = "";
    if (!set_field(engine.store, args, &rec, &err)) {
        return "ERR " + err;
    }
    engine.history.record(rec);
    return "OK OFFER " + args[0];
}

static string handle_update(Engine &engine, const vector<string> &args) {
    Record rec;
    string err = "";
    if (!replace_fields(engine.store, args, &rec, &err)) {
        return "ERR " + err;
    }
    engine.history.record(rec);
    return "OK UPDATE " + args[0];
}

static string handle_delete(Engine &engine, const vector<string> &args) {
    Record rec;
    string err = "";
    if (!delete_offer(engine.store, args, &rec, &err)) {
        return "ERR " + err;
    }
    engine.history.record(rec);
    return "OK DELETE " + args[0];
}

static string handle_query(Engine &engine, const vector<string> &args) {
    Filters filters = parse_filters(args);
    if (!filters.ok) {
        return "ERR BAD_ARG";
    }
    vector<Offer> rows = collect(engine.store, filters);
    vector<string> lines = listing_lines(rows);
    lines.push_back("COUNT " + to_string(rows.size()));
    return join_lines(lines);
}

static string handle_top(Engine &engine, const vector<string> &args) {
    if (args.size() != 2) {
        return "ERR BAD_ARG";
    }
    if (!is_ident(args[0])) {
        return "ERR BAD_ARG";
    }
    long long k = 0;
    if (!parse_range(args[1], 1, 100, &k)) {
        return "ERR BAD_ARG";
    }
    vector<Offer> rows = engine.store.buyable_by_product(args[0]);
    vector<Offer> picked = top_k(rows, static_cast<size_t>(k));
    vector<string> lines = rank_lines(picked);
    lines.push_back("COUNT " + to_string(picked.size()));
    return join_lines(lines);
}

static string handle_stats(Engine &engine, const vector<string> &args) {
    if (args.size() != 1 || !is_ident(args[0])) {
        return "ERR BAD_ARG";
    }
    vector<Offer> all_rows = engine.store.by_product(args[0]);
    vector<Offer> buyable = engine.store.buyable_by_product(args[0]);
    return join_lines(report(args[0], all_rows, buyable));
}

static string handle_undo(Engine &engine, const vector<string> &args) {
    long long count = 1;
    if (args.size() == 1) {
        if (!parse_range(args[0], 1, 1000, &count)) {
            return "ERR BAD_ARG";
        }
    } else if (args.size() > 1) {
        return "ERR BAD_ARG";
    }
    int applied = engine.history.undo(engine.store, static_cast<int>(count));
    return "UNDONE " + to_string(applied) + "\nSIZE " + to_string(engine.store.size());
}

string Engine::dispatch(const string &line) {
    vector<string> tokens = tokenize(line);
    if (tokens.empty()) {
        return "";
    }
    string verb = tokens[0];
    for (size_t i = 0; i < verb.size(); i += 1) {
        if (verb[i] >= 'a' && verb[i] <= 'z') {
            verb[i] = static_cast<char>(verb[i] - 'a' + 'A');
        }
    }
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (verb == "QUIT") {
        return "QUIT";
    }
    if (verb == "ADD") {
        return handle_add(*this, args);
    }
    if (verb == "OFFER") {
        return handle_offer(*this, args);
    }
    if (verb == "UPDATE") {
        return handle_update(*this, args);
    }
    if (verb == "DELETE") {
        return handle_delete(*this, args);
    }
    if (verb == "QUERY") {
        return handle_query(*this, args);
    }
    if (verb == "TOP") {
        return handle_top(*this, args);
    }
    if (verb == "STATS") {
        return handle_stats(*this, args);
    }
    if (verb == "UNDO") {
        return handle_undo(*this, args);
    }
    if (verb == "SAVINGS") {
        if (args.size() != 2) {
            return "ERR BAD_ARG";
        }
        long long ref = 0;
        long long best = 0;
        if (!parse_int(args[0], &ref) || !parse_int(args[1], &best)) {
            return "ERR BAD_ARG";
        }
        if (ref < 0 || best < 0) {
            return "ERR BAD_ARG";
        }
        return "SAVINGS " + to_string(savings(ref, best));
    }
    if (verb == "SIZE") {
        if (!args.empty()) {
            return "ERR BAD_ARG";
        }
        return "SIZE " + to_string(this->store.size());
    }
    if (verb == "DEPTH") {
        if (!args.empty()) {
            return "ERR BAD_ARG";
        }
        return "DEPTH " + to_string(this->history.depth());
    }
    return "ERR BAD_CMD";
}

int main(void) {
    Engine engine;
    string line;
    vector<string> out;
    while (getline(cin, line)) {
        string result = engine.dispatch(line);
        if (result.empty()) {
            continue;
        }
        if (result == "QUIT") {
            break;
        }
        out.push_back(result);
    }
    for (size_t i = 0; i < out.size(); i += 1) {
        cout << out[i] << "\n";
    }
    return 0;
}
