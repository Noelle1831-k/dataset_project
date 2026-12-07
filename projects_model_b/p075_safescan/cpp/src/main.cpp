#include "common.hpp"

using namespace std;

namespace engine {

namespace {

bool is_blank(const string &line) {
    return line.find_first_not_of(" \t\r\n\v\f") == string::npos;
}

}

vector<string> route_command(Registry &registry, Journal &journal,
                             const string &verb, const vector<string> &args,
                             bool &stop) {
    stop = false;
    OperationEngine ops(registry, journal);
    if (verb == "EXIT" || verb == "QUIT") {
        if (!args.empty()) {
            return {error_line(Status::Syntax)};
        }
        stop = true;
        return {};
    }
    if (verb == "REPORT") {
        if (!args.empty()) {
            return {error_line(Status::Syntax)};
        }
        return format_report(compute_stats(registry.all()));
    }
    if (verb == "INSPECT") {
        if (args.size() != 1) {
            return {error_line(Status::Syntax)};
        }
        string rid;
        if (!parse_id(args[0], rid)) {
            return {error_line(Status::BadArg)};
        }
        const Record *rec = registry.find(rid);
        if (rec == nullptr) {
            return {error_line(Status::NotFound)};
        }
        return {format_record(*rec)};
    }
    if (verb == "FILTER") {
        if (args.size() != 2) {
            return {error_line(Status::Syntax)};
        }
        string mode = args[0];
        for (char &ch : mode) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        if (!is_filter_mode(mode)) {
            return {error_line(Status::BadArg)};
        }
        i64 number = 0;
        string text;
        if (!decode_filter(mode, args[1], number, text)) {
            bool numeric = mode == "minrisk" || mode == "maxrisk" || mode == "minsize";
            return {error_line(numeric ? Status::Bounds : Status::BadArg)};
        }
        vector<string> rows = filter_lines(registry.all(), mode, number, text);
        if (rows.empty()) {
            return {"EMPTY"};
        }
        return rows;
    }
    if (verb == "LEADERBOARD") {
        if (args.size() != 1) {
            return {error_line(Status::Syntax)};
        }
        i64 k = 0;
        if (!parse_uint(args[0], 1, 64, k)) {
            return {error_line(Status::Bounds)};
        }
        if (registry.size() == 0) {
            return {"EMPTY"};
        }
        return leaderboard_lines(registry.all(), static_cast<size_t>(k));
    }
    if (verb == "REGISTER" || verb == "UPDATE" || verb == "REMOVE" || verb == "ROLLBACK") {
        return ops.execute(verb, args);
    }
    return {error_line(Status::Unknown)};
}

}

using namespace engine;

int main() {
    Registry registry;
    Journal journal;
    string raw;
    while (getline(cin, raw)) {
        if (is_blank(raw)) {
            continue;
        }
        Parsed parsed = split_line(raw);
        if (!parsed.valid) {
            cout << error_line(Status::Syntax) << '\n';
            continue;
        }
        bool stop = false;
        vector<string> lines = route_command(registry, journal, parsed.verb, parsed.args, stop);
        for (const string &line : lines) {
            cout << line << '\n';
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
