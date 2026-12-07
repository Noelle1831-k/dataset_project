#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::route(OperationEngine &engine, const string &command,
                             const map<string, string> &args) {
    if (command == "REGISTER") return engine.create(args);
    if (command == "UPDATE") return engine.update(args);
    if (command == "REMOVE") return engine.remove(args);
    if (command == "ROLLBACK") return engine.rollback(args);
    if (command == "FILTER") return filter_datasets(engine.registry(), args);
    if (command == "RANK") return rank_datasets(engine.registry(), args);
    if (command == "REPORT") {
        for (const auto &entry : args) {
            if (entry.first != "id") throw LexError("SYNTAX");
        }
        if (!args.count("id")) throw LexError("BAD_ARG");
        const string ident = decode_id(args.at("id"));
        const Dataset *dataset = engine.registry().find(ident);
        if (dataset == nullptr) return {"ERR NOT_FOUND"};
        return format_report(*dataset, compute_stats(*dataset));
    }
    return {"ERR SYNTAX"};
}

int engine::run_stream(istream &input, ostream &output) {
    OperationEngine engine;
    string raw;
    while (getline(input, raw)) {
        if (raw.find_first_not_of(" \t\r\n") == string::npos) continue;
        try {
            const Lexed lexed = lex_line(raw);
            if (lexed.command == "EXIT" || lexed.command == "QUIT") {
                if (!lexed.fields.empty()) output << "ERR SYNTAX\n";
                return 0;
            }
            const auto args = parse_pairs(lexed.fields);
            const vector<string> lines = route(engine, lexed.command, args);
            for (const string &line : lines) output << line << '\n';
        } catch (const LexError &error) {
            output << "ERR " << error.code << '\n';
        } catch (const exception &) {
            output << "ERR BAD_ARG\n";
        }
    }
    return 0;
}

int main() {
    ios::sync_with_stdio(false);
    return engine::run_stream(cin, cout);
}
