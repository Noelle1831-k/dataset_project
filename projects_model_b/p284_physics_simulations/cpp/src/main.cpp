#include "common.hpp"
using namespace std;
using namespace engine;

static vector<string> body_keys() {
    vector<string> keys{"id"};
    for (const string &name : body_fields()) keys.push_back(name);
    return keys;
}

static Body decode_body(const vector<string> &args) {
    map<string, string> pairs = parse_pairs(args);
    select_keys(pairs, body_keys(), body_keys());
    string ident = parse_identifier(pairs.at("id"));
    i64 mass = read_scalar(pairs, "mass", 1, 10000);
    i64 x = read_scalar(pairs, "x", -1000000, 1000000);
    i64 v = read_scalar(pairs, "v", -100000, 100000);
    i64 q = read_scalar(pairs, "q", -1000, 1000);
    return make_body(ident, mass, x, v, q);
}

static vector<string> handle_register(const vector<string> &args, Engine &engine) {
    Body body = decode_body(args);
    engine.register_body(body);
    return {render_body("OK REGISTER", body)};
}

static vector<string> handle_update(const vector<string> &args, Engine &engine) {
    map<string, string> pairs = parse_pairs(args);
    select_keys(pairs, body_keys(), {"id"});
    string ident = parse_identifier(pairs.at("id"));
    map<string, i64> changes;
    for (const string &name : body_fields()) {
        if (pairs.count(name) != 0) {
            FieldBounds bounds = bounds_for(name);
            changes[name] = read_scalar(pairs, name, bounds.low, bounds.high);
        }
    }
    Body revised = engine.update(ident, changes);
    return {render_body("OK UPDATE", revised)};
}

static vector<string> handle_remove(const vector<string> &args, Engine &engine) {
    map<string, string> pairs = parse_pairs(args);
    select_keys(pairs, {"id"}, {"id"});
    string ident = parse_identifier(pairs.at("id"));
    engine.remove(ident);
    return {"OK REMOVE id=" + ident};
}

static vector<string> handle_step(const vector<string> &args, Engine &engine) {
    map<string, string> pairs = parse_pairs(args);
    select_keys(pairs, {"ticks", "g"}, {"ticks"});
    i64 ticks = read_scalar(pairs, "ticks", 1, 1000);
    i64 gravity = read_scalar(pairs, "g", -1000, 1000, 0);
    i64 bodies = engine.step(ticks, gravity);
    return {"OK STEP ticks=" + to_string(ticks) + " g=" + to_string(gravity) +
            " bodies=" + to_string(bodies) + " time=" + to_string(engine.time)};
}

static vector<string> handle_rollback(const vector<string> &args, Engine &engine) {
    map<string, string> pairs = parse_pairs(args);
    select_keys(pairs, {"n"}, {"n"});
    i64 count = read_scalar(pairs, "n", 1, 64);
    i64 bodies = engine.rollback(count);
    return {"OK ROLLBACK n=" + to_string(count) + " bodies=" + to_string(bodies) +
            " time=" + to_string(engine.time) + " rev=" + to_string(engine.history_size())};
}

static FilterSpec build_spec(const map<string, string> &pairs) {
    FilterSpec spec;
    vector<string> names{"mass", "x", "v", "q"};
    for (const string &name : names) {
        i64 low = name == "mass" ? 0 : (name == "q" ? -1000 : (name == "v" ? -1000000 : -1000000000000LL));
        i64 high = name == "mass" ? 10000 : (name == "q" ? 1000 : (name == "v" ? 1000000 : 1000000000000LL));
        for (const string &edge : vector<string>{"min", "max"}) {
            string key = name + "_" + edge;
            if (pairs.count(key) != 0) spec.bounds[key] = read_scalar(pairs, key, low, high);
        }
        auto lower = spec.bounds.find(name + "_min");
        auto upper = spec.bounds.find(name + "_max");
        if (lower != spec.bounds.end() && upper != spec.bounds.end() && lower->second > upper->second)
            fail(Status::BadArg, "inverted range");
    }
    return spec;
}

static vector<string> handle_filter(const vector<string> &args, Engine &engine) {
    map<string, string> pairs = parse_pairs(args);
    vector<string> allowed{"sort", "desc", "limit"};
    for (const string &name : vector<string>{"mass", "x", "v", "q"}) {
        allowed.push_back(name + "_min");
        allowed.push_back(name + "_max");
    }
    select_keys(pairs, allowed, {});
    FilterSpec spec = build_spec(pairs);
    string sort_key = read_literal(pairs, "sort", {"id", "mass", "x", "v", "ke"}, "id");
    bool descending = read_scalar(pairs, "desc", 0, 1, 0) == 1;
    i64 limit = read_scalar(pairs, "limit", 0, MAX_BODIES, MAX_BODIES);
    Ranked ranked = select_bodies(engine.registry.all(), spec, sort_key, descending, limit);
    vector<string> lines{"FILTER matched=" + to_string(ranked.matched) +
                         " returned=" + to_string(ranked.visible.size())};
    for (const Body &body : ranked.visible) lines.push_back(render_body("ITEM", body));
    return lines;
}

static vector<string> handle_report(const vector<string> &args, Engine &engine) {
    map<string, string> pairs = parse_pairs(args);
    select_keys(pairs, {"id"}, {});
    if (pairs.count("id") != 0) {
        string ident = parse_identifier(pairs.at("id"));
        return {render_body("BODY", engine.registry.get(ident))};
    }
    return {render_report(evaluate(engine.registry.all(), engine.steps, engine.time))};
}

static vector<string> dispatch(const string &command, const vector<string> &args, Engine &engine) {
    if (command == "REGISTER") return handle_register(args, engine);
    if (command == "UPDATE") return handle_update(args, engine);
    if (command == "REMOVE") return handle_remove(args, engine);
    if (command == "STEP") return handle_step(args, engine);
    if (command == "ROLLBACK") return handle_rollback(args, engine);
    if (command == "FILTER") return handle_filter(args, engine);
    if (command == "REPORT") return handle_report(args, engine);
    fail(Status::Unknown, "unknown command");
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Engine engine;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) continue;
        string command = tokens[0];
        for (char &ch : command) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
        if (command == "EXIT" || command == "QUIT") break;
        vector<string> args(tokens.begin() + 1, tokens.end());
        try {
            vector<string> output = dispatch(command, args, engine);
            for (const string &row : output) cout << row << "\n";
        } catch (const ProtocolError &error) {
            cout << "ERR " << status_name(error.status) << "\n";
        } catch (const exception &) {
            cout << "ERR ARG\n";
        } catch (...) {
            cout << "ERR ARG\n";
        }
    }
    return 0;
}
