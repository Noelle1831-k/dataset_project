#include "common.hpp"
using namespace std;
using namespace engine;

namespace {

Status route(const vector<string>& tokens, OperationEngine& engine,
             Repository& repository, Journal& journal,
             vector<string>& lines, bool& stop) {
    string command = tokens[0];
    for (char& ch : command) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    if (command == "EXIT" || command == "QUIT") {
        if (tokens.size() != 1) {
            return Status::BadSyntax;
        }
        stop = true;
        return Status::Ok;
    }
    if (command == "DEFINE" || command == "UPDATE" ||
        command == "REMOVE" || command == "CONVERT") {
        vector<string> arguments(tokens.begin() + 1, tokens.end());
        if (command == "DEFINE") {
            return ops_define(engine, arguments, lines);
        }
        if (command == "UPDATE") {
            return ops_update(engine, arguments, lines);
        }
        if (command == "REMOVE") {
            return ops_remove(engine, arguments, lines);
        }
        return ops_convert(engine, arguments, lines);
    }
    if (command == "FILTER") {
        map<string, string> pairs;
        Status status = lex_pairs(vector<string>(tokens.begin() + 1, tokens.end()),
                                  {"category", "from"}, pairs);
        if (status != Status::Ok) {
            return status;
        }
        status = lex_required(pairs, {"category"}, {"from"});
        if (status != Status::Ok) {
            return status;
        }
        string category, source;
        if (lex_name(pairs["category"], category) != Status::Ok) {
            return Status::BadName;
        }
        const bool has_source = pairs.count("from") != 0;
        if (has_source && lex_name(pairs["from"], source) != Status::Ok) {
            return Status::BadName;
        }
        const vector<Record> records =
            search_filter(repository, category, has_source, source);
        lines.push_back(metrics_stats(records));
        for (const Record& record : records) {
            lines.push_back(metrics_record(record));
        }
        return Status::Ok;
    }
    if (command == "LEADERBOARD") {
        map<string, string> pairs;
        Status status = lex_pairs(vector<string>(tokens.begin() + 1, tokens.end()),
                                  {"category", "k"}, pairs);
        if (status != Status::Ok) {
            return status;
        }
        status = lex_required(pairs, {"category"}, {"k"});
        if (status != Status::Ok) {
            return status;
        }
        string category;
        if (lex_name(pairs["category"], category) != Status::Ok) {
            return Status::BadName;
        }
        i64 k = DEFAULT_K;
        if (pairs.count("k") != 0 && lex_int(pairs["k"], 1, 100, k) != Status::Ok) {
            return Status::BadInt;
        }
        lines = metrics_ranks(search_leaderboard(repository, category,
                                                  static_cast<int>(k)));
        return Status::Ok;
    }
    if (command == "ROLLBACK") {
        map<string, string> pairs;
        Status status = lex_pairs(vector<string>(tokens.begin() + 1, tokens.end()),
                                  {"steps"}, pairs);
        if (status != Status::Ok) {
            return status;
        }
        status = lex_required(pairs, {"steps"}, {});
        if (status != Status::Ok) {
            return status;
        }
        i64 steps = 0;
        if (lex_int(pairs["steps"], -MAX_INT, MAX_INT, steps) != Status::Ok) {
            return Status::BadInt;
        }
        if (steps < 1) {
            return Status::NoHistory;
        }
        i64 restored = 0, sequence = 0, records = 0;
        status = journal_rollback(journal, repository, steps, restored, sequence, records);
        if (status != Status::Ok) {
            return status;
        }
        lines.push_back("OK ROLLBACK steps=" + to_string(restored) +
                        " records=" + to_string(records) +
                        " seq=" + to_string(sequence));
        return Status::Ok;
    }
    return Status::UnknownCommand;
}

}  // namespace

int main(void) {
    Repository repository;
    Journal journal;
    OperationEngine engine(repository, journal);
    char buffer[8192];
    while (fgets(buffer, sizeof(buffer), stdin) != nullptr) {
        string line(buffer);
        while (!line.empty() && (line.back() == '\n' || line.back() == '\r')) {
            line.pop_back();
        }
        vector<string> tokens;
        lex_tokenize(line, tokens);
        if (tokens.empty()) {
            continue;
        }
        vector<string> lines;
        bool stop = false;
        Status status = route(tokens, engine, repository, journal, lines, stop);
        if (status != Status::Ok) {
            printf("ERR %s\n", status_code(status).c_str());
        } else {
            for (const string& output : lines) {
                printf("%s\n", output.c_str());
            }
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
