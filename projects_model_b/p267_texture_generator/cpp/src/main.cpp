#include "common.hpp"

namespace engine {

using namespace std;

const char *status_code(Status st) {
    switch (st) {
        case Status::Ok:
            return "OK";
        case Status::Syntax:
            return "SYNTAX";
        case Status::BadArg:
            return "ARG";
        case Status::Bounds:
            return "BOUNDS";
        case Status::Duplicate:
            return "DUPLICATE";
        case Status::NotFound:
            return "NOT_FOUND";
        case Status::Empty:
            return "EMPTY";
        case Status::Rollback:
            return "ROLLBACK";
        default:
            break;
    }
    return "SYNTAX";
}

namespace {

vector<string> err_line(Status st) {
    return {"ERR " + string(status_code(st))};
}

bool has_key(const map<string, string> &pairs, const string &key) {
    return pairs.find(key) != pairs.end();
}

vector<string> route_leaderboard(const map<string, string> &pairs, OperationEngine &engine) {
    auto key_entry = pairs.find("key");
    if (key_entry == pairs.end()) {
        return err_line(Status::Syntax);
    }
    string raw_key;
    Status status = decode_mode("key", key_entry->second, raw_key);
    if (status != Status::Ok) {
        return err_line(status);
    }
    i64 top = 3;
    auto top_entry = pairs.find("top");
    if (top_entry != pairs.end()) {
        status = decode_int("top", top_entry->second, top);
        if (status != Status::Ok) {
            return err_line(status);
        }
    }
    string key = lower_ascii(raw_key);
    vector<Texture> items = top_k(engine.registry, key, top);
    if (items.empty()) {
        return err_line(Status::Empty);
    }
    return format_leaderboard(key, items);
}

vector<string> route_report(const map<string, string> &pairs, OperationEngine &engine) {
    bool has_id = has_key(pairs, "id");
    bool has_mode = has_key(pairs, "mode");
    if (has_id == has_mode) {
        return err_line(Status::BadArg);
    }
    if (has_mode) {
        string mode;
        Status status = decode_mode("mode", pairs.at("mode"), mode);
        if (status != Status::Ok) {
            return err_line(status);
        }
        if (engine.registry.count() == 0) {
            return err_line(Status::Empty);
        }
        return format_report_all(engine.registry);
    }
    const Texture *tex = engine.registry.get(pairs.at("id"));
    if (tex == nullptr) {
        return err_line(Status::NotFound);
    }
    return format_report(*tex);
}

vector<string> route(const string &command, const map<string, string> &pairs, OperationEngine &engine) {
    if (command == "DEFINE") {
        Status status = engine.define(pairs);
        return status == Status::Ok ? vector<string>{"OK DEFINE id=" + pairs.at("id")} : err_line(status);
    }
    if (command == "UPDATE") {
        Status status = engine.update(pairs);
        return status == Status::Ok ? vector<string>{"OK UPDATE id=" + pairs.at("id")} : err_line(status);
    }
    if (command == "REMOVE") {
        Status status = engine.remove(pairs);
        return status == Status::Ok ? vector<string>{"OK REMOVE id=" + pairs.at("id")} : err_line(status);
    }
    if (command == "ROLLBACK") {
        Status status = engine.rollback(pairs);
        if (status != Status::Ok) {
            return err_line(status);
        }
        return {"OK ROLLBACK steps=" + pairs.at("steps")
            + " restored=" + to_string(engine.registry.count())};
    }
    if (command == "FILTER") {
        Criteria crit;
        Status status = collect_criteria(pairs, crit);
        if (status != Status::Ok) {
            return err_line(status);
        }
        return format_filter(select(engine.registry, crit));
    }
    if (command == "LEADERBOARD") {
        return route_leaderboard(pairs, engine);
    }
    if (command == "REPORT") {
        return route_report(pairs, engine);
    }
    return err_line(Status::Syntax);
}

}  // namespace

LineResult handle_line(const string &text, OperationEngine &engine) {
    LineResult result;
    vector<string> tokens = tokenize(text);
    if (tokens.empty()) {
        return result;
    }
    string command = tokens[0];
    for (char &ch : command) {
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - 'a' + 'A');
        }
    }
    if (command == "EXIT" || command == "QUIT") {
        result.stop = true;
        return result;
    }
    map<string, string> pairs;
    Status status = parse_pairs(vector<string>(tokens.begin() + 1, tokens.end()), pairs);
    if (status != Status::Ok) {
        result.lines = err_line(status);
        return result;
    }
    status = check_keys(command, pairs);
    if (status != Status::Ok) {
        result.lines = err_line(status);
        return result;
    }
    result.lines = route(command, pairs, engine);
    return result;
}

int run_session(std::istream &in, std::ostream &out) {
    OperationEngine engine;
    string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        LineResult result = handle_line(line, engine);
        for (const string &item : result.lines) {
            out << item << "\n";
        }
        if (result.stop) {
            break;
        }
    }
    return 0;
}

}  // namespace engine

int main() {
    std::ios::sync_with_stdio(false);
    return engine::run_session(std::cin, std::cout);
}
