#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
string uppercase(string value) {
    for (char &ch : value) ch = static_cast<char>(toupper(ch));
    return value;
}

vector<string> dispatch(Engine &engine, Registry &repo,
                        const vector<string> &tokens) {
    const string command = uppercase(tokens[0]);
    const vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "REGISTER") return {engine.register_item(args)};
    if (command == "SCAN") return {engine.scan(args)};
    if (command == "QUARANTINE") return {engine.quarantine(args)};
    if (command == "ROLLBACK") return {engine.rollback(args)};
    if (command == "FILTER") {
        const SearchResult result = filter_items(repo.all(), args);
        if (result.status != StatusCode::Ok) return {"ERR ARG"};
        vector<string> lines;
        for (const Threat &item : result.rows) {
            lines.push_back(render_row(item));
        }
        lines.push_back("COUNT " + to_string(result.rows.size()));
        return lines;
    }
    if (command == "LEADERBOARD") {
        if (args.size() != 1) return {"ERR ARG"};
        i64 count = 0;
        if (!parse_bounded(args[0], 1, 20, count)) return {"ERR ARG"};
        vector<Threat> ranked = top_k(repo.all(), static_cast<int>(count));
        vector<string> lines;
        for (size_t index = 0; index < ranked.size(); ++index) {
            lines.push_back(render_rank(static_cast<int>(index) + 1,
                                        ranked[index]));
        }
        lines.push_back("SHOWN " + to_string(ranked.size()));
        return lines;
    }
    if (command == "REPORT") {
        if (!args.empty()) return {"ERR ARG"};
        return render_report(evaluate_metrics(repo.all()));
    }
    return {"ERR SYNTAX"};
}
}  // namespace

int main() {
    Registry repo;
    Journal journal;
    Engine engine(repo, journal);
    string line;
    while (getline(cin, line)) {
        const vector<string> tokens = lex_line(line);
        if (tokens.empty()) continue;
        const string command = uppercase(tokens[0]);
        if (command == "EXIT" || command == "QUIT") break;
        for (const string &output : dispatch(engine, repo, tokens)) {
            cout << output << '\n';
        }
    }
    return 0;
}
