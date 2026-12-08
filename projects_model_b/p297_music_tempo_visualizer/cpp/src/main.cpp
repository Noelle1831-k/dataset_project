#include <iostream>
#include "common.hpp"

namespace engine {
using namespace std;

string status_code(Status status) {
    if (status == Status::BadArg) return "BAD_ARG";
    if (status == Status::NotFound) return "NOT_FOUND";
    if (status == Status::Duplicate) return "DUPLICATE";
    if (status == Status::Empty) return "EMPTY";
    return "SYNTAX";
}

namespace {
string trim_line(const string& text) {
    size_t begin = text.find_first_not_of(" \t\r\n");
    if (begin == string::npos) return "";
    size_t end = text.find_last_not_of(" \t\r\n");
    return text.substr(begin, end - begin + 1);
}
}

CliApp::CliApp() : registry_(), journal_(), engine_(registry_, journal_) {}

bool CliApp::dispatch(const string& command, const vector<string>& argv,
                      string& output, bool& stop, Status& status) {
    if (command == "EXIT" || command == "QUIT") {
        if (!argv.empty()) {
            status = Status::Syntax;
            return false;
        }
        stop = true;
        status = Status::Ok;
        return true;
    }
    Args args;
    if (command == "LOAD") {
        if (!lex_decode(argv, {"id", "bpm", "bars", "style"},
                        {"id", "bpm", "bars", "style"}, args, status)) return false;
        return engine_.load(args, output, status);
    }
    if (command == "SET") {
        if (!lex_decode(argv, {"id", "bar", "bpm"}, {"id", "bar", "bpm"},
                        args, status)) return false;
        return engine_.set_tempo(args, output, status);
    }
    if (command == "ROLLBACK") {
        if (!lex_decode(argv, {"id"}, {"id"}, args, status)) return false;
        return engine_.rollback(args, output, status);
    }
    if (command == "REPORT") {
        if (!lex_decode(argv, {"id"}, {"id"}, args, status)) return false;
        if (!lex_is_track_id(args.at("id"))) {
            status = Status::BadArg;
            return false;
        }
        const Track* track = registry_.find(args.at("id"));
        if (track == nullptr) {
            status = Status::NotFound;
            return false;
        }
        output = met_format_report(*track, met_compute(*track));
        status = Status::Ok;
        return true;
    }
    if (command == "VISUALIZE") {
        if (!lex_decode(argv, {"id", "mode", "width"},
                        {"id", "mode", "width"}, args, status)) return false;
        if (!lex_is_track_id(args.at("id"))) {
            status = Status::BadArg;
            return false;
        }
        const Track* track = registry_.find(args.at("id"));
        if (track == nullptr) {
            status = Status::NotFound;
            return false;
        }
        if (!dom_valid_style(args.at("mode"))) {
            status = Status::BadArg;
            return false;
        }
        i64 width = 0;
        if (!lex_parse_int(args.at("width"), 8, 64, width, status)) return false;
        Stats stats = met_compute(*track);
        ostringstream line;
        line << "VISUAL id=" << track->id << " mode=" << args.at("mode")
             << " width=" << width << " peak=" << stats.peak << "\nSPARK "
             << met_render_spark(*track, args.at("mode"), static_cast<int>(width));
        output = line.str();
        status = Status::Ok;
        return true;
    }
    if (command == "FILTER") {
        if (!lex_decode(argv, {"min_bpm", "max_bpm", "style"},
                        {"min_bpm", "max_bpm"}, args, status)) return false;
        i64 minimum = 0;
        i64 maximum = 0;
        if (!lex_parse_int(args.at("min_bpm"), 20, 300, minimum, status) ||
            !lex_parse_int(args.at("max_bpm"), 20, 300, maximum, status)) return false;
        if (minimum > maximum) {
            status = Status::BadArg;
            return false;
        }
        string style;
        if (args.count("style") != 0) {
            if (!dom_valid_style(args.at("style"))) {
                status = Status::BadArg;
                return false;
            }
            style = args.at("style");
        }
        if (!srch_filter(registry_, minimum, maximum, style, output)) return false;
        status = Status::Ok;
        return true;
    }
    if (command == "LEADERBOARD") {
        if (!lex_decode(argv, {"metric", "k"}, {"metric", "k"},
                        args, status)) return false;
        const string& metric = args.at("metric");
        if (metric != "mean" && metric != "peak" && metric != "variance") {
            status = Status::BadArg;
            return false;
        }
        i64 limit = 0;
        if (!lex_parse_int(args.at("k"), 1, 10, limit, status)) return false;
        if (!srch_leaderboard(registry_, metric, limit, output)) return false;
        status = Status::Ok;
        return true;
    }
    status = Status::Syntax;
    return false;
}

int CliApp::run() {
    string raw;
    while (getline(cin, raw)) {
        string line = trim_line(raw);
        if (line.empty()) continue;
        istringstream stream(line);
        vector<string> tokens;
        string token;
        while (stream >> token) tokens.push_back(token);
        if (tokens.empty()) continue;
        string command = tokens[0];
        vector<string> argv(tokens.begin() + 1, tokens.end());
        string output;
        bool stop = false;
        Status status = Status::Ok;
        try {
            bool ok = dispatch(command, argv, output, stop, status);
            if (!ok) {
                cout << "ERR " << status_code(status) << "\n";
                continue;
            }
            if (stop) break;
            if (!output.empty()) cout << output << "\n";
        } catch (const exception&) {
            cout << "ERR BAD_ARG\n";
        }
    }
    return 0;
}
}

int main() {
    engine::CliApp app;
    return app.run();
}
