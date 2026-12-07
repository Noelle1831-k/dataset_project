#include "common.hpp"

using namespace std;
using namespace engine;

static vector<string> handleQuery(const vector<string> &tokens, const Registry &registry,
                                  const Journal &journal) {
    if (tokens.size() < 2) return {"ERR ARG_COUNT"};
    string kind = tokens[1];
    for (char &ch : kind) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    if (kind == "BLOCKS") {
        optional<int> color;
        if (tokens.size() == 3 && tokens[2].size() >= 6 &&
            tokens[2].compare(0, 6, "color=") == 0) {
            color = parseColor(tokens[2].substr(6));
            if (!color) return {"ERR COLOR"};
        } else if (tokens.size() != 2) {
            return {"ERR ARG_COUNT"};
        }
        vector<Block> rows = filterBlocks(registry, color);
        vector<string> lines{"OK QUERY BLOCKS n=" + to_string(rows.size())};
        for (const Block &block : rows) {
            ostringstream out;
            out << "BLOCK id=" << block.id << " color=" << colorName(block.color)
                << " cell=" << block.row << "," << block.col;
            lines.push_back(out.str());
        }
        return lines;
    }
    if (kind == "LINKS") {
        if (tokens.size() != 2) return {"ERR ARG_COUNT"};
        vector<Link> rows = scanLinks(registry);
        vector<string> lines{"OK QUERY LINKS n=" + to_string(rows.size())};
        for (const Link &link : rows) {
            ostringstream out;
            out << "LINK a=" << link.a << " b=" << link.b << " color=" << colorName(link.color);
            lines.push_back(out.str());
        }
        return lines;
    }
    if (kind == "TOP") {
        if (tokens.size() != 3) return {"ERR ARG_COUNT"};
        i64 limit = 0;
        if (!lexInt(tokens[2], 1, MAX_TOP, limit)) return {"ERR RANGE"};
        vector<RankRow> rows = leaderboard(registry, static_cast<int>(limit));
        vector<string> lines{"OK QUERY TOP n=" + to_string(rows.size())};
        for (size_t index = 0; index < rows.size(); ++index) {
            ostringstream out;
            out << "RANK rank=" << (index + 1) << " color=" << rows[index].color
                << " links=" << rows[index].links << " score=" << rows[index].score;
            lines.push_back(out.str());
        }
        return lines;
    }
    if (kind == "STATS") {
        if (tokens.size() != 2) return {"ERR ARG_COUNT"};
        return renderStats(rollup(registry));
    }
    if (kind == "HISTORY") {
        if (tokens.size() != 2) return {"ERR ARG_COUNT"};
        vector<string> actions = journal.history();
        vector<string> lines{"OK QUERY HISTORY n=" + to_string(actions.size())};
        for (size_t index = 0; index < actions.size(); ++index) {
            lines.push_back("HIST seq=" + to_string(index + 1) + " action=" + actions[index]);
        }
        return lines;
    }
    return {"ERR QUERY"};
}

int main(void) {
    Registry registry;
    Journal journal;
    OperationEngine operations(registry, journal);
    vector<string> output;
    string raw;
    while (getline(cin, raw)) {
        vector<string> tokens = tokenize(raw);
        if (tokens.empty()) continue;
        string command = commandOf(tokens);
        if (command == "EXIT" || command == "QUIT") break;
        if (command == "INIT") {
            vector<string> lines = operations.init(tokens);
            output.insert(output.end(), lines.begin(), lines.end());
            continue;
        }
        if (registry.width <= 0) {
            output.push_back("ERR STATE");
            continue;
        }
        vector<string> lines;
        if (command == "PLACE") lines = operations.place(tokens);
        else if (command == "LINK") lines = operations.link(tokens);
        else if (command == "UNDO") lines = tokens.size() == 1 ? operations.undo() : vector<string>{"ERR ARG_COUNT"};
        else if (command == "EVAL") lines = tokens.size() == 1 ? renderEval(evaluate(registry)) : vector<string>{"ERR ARG_COUNT"};
        else if (command == "QUERY") lines = handleQuery(tokens, registry, journal);
        else lines = {"ERR UNKNOWN_CMD"};
        output.insert(output.end(), lines.begin(), lines.end());
    }
    for (const string &line : output) cout << line << '\n';
    return 0;
}
