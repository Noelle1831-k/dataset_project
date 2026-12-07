#include "common.hpp"

#include <iostream>

using namespace std;
using namespace engine;

namespace {

string upper_word(string word) {
    for (char& ch : word) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return word;
}

string perform_report(OperationEngine& engine, const vector<string>& tokens) {
    Args args;
    if (!decode_args(tokens, args)) {
        return "ERR SYNTAX";
    }
    Repository& repository = engine.repository();
    if (args.count("id") != 0 && args.size() == 1) {
        const Member* member = repository.find_member(args.at("id"));
        if (member == nullptr) {
            return "ERR NOT_FOUND";
        }
        const size_t appointments = repository.appointments_for(member->id).size();
        const int next_day = next_appointment(repository, member->id);
        return member_report(*member, appointments, next_day);
    }
    const vector<string> allowed = {"metric", "top", "role", "min_age", "max_age"};
    for (const auto& item : args) {
        if (find(allowed.begin(), allowed.end(), item.first) == allowed.end()) {
            return "ERR SYNTAX";
        }
    }
    if (args.count("metric") == 0 || args.count("top") == 0) {
        return "ERR SYNTAX";
    }
    const string metric = args.at("metric");
    int top = 0;
    if ((metric != "score" && metric != "bmi" && metric != "steps" &&
         metric != "weight" && metric != "logs") ||
        !parse_int(args.at("top"), 1, 20, top)) {
        return "ERR BAD_ARG";
    }
    int role = -1;
    if (args.count("role") != 0) {
        role = role_from_text(args.at("role"));
        if (role < 0) {
            return "ERR BAD_ARG";
        }
    }
    const string low_text = args.count("min_age") != 0 ? args.at("min_age") : "0";
    const string high_text = args.count("max_age") != 0 ? args.at("max_age") : "120";
    int low = 0;
    int high = 0;
    if (!parse_int(low_text, 0, 120, low) || !parse_int(high_text, 0, 120, high) ||
        low > high) {
        return "ERR BAD_ARG";
    }
    const vector<Member> selected = filter_members(repository.ordered_members(),
                                                   role, low, high);
    const vector<Member> rows = leaderboard(selected, metric, top);
    string output;
    for (size_t i = 0; i < rows.size(); ++i) {
        if (!output.empty()) {
            output += "\n";
        }
        output += rank_line(static_cast<int>(i) + 1, rows[i], metric);
    }
    if (!output.empty()) {
        output += "\n";
    }
    output += summary_line(selected);
    return output;
}

string dispatch(OperationEngine& engine, const string& command,
                const vector<string>& tokens) {
    Args args;
    decode_args(tokens, args);
    if (command == "REGISTER") {
        return engine.handle_register(args);
    }
    if (command == "UPDATE") {
        return engine.handle_update(args);
    }
    if (command == "REMOVE") {
        return engine.handle_remove(args);
    }
    if (command == "LOG") {
        return engine.handle_log(args);
    }
    if (command == "SCHEDULE") {
        return engine.handle_schedule(args);
    }
    if (command == "ROLLBACK") {
        return engine.handle_rollback(args);
    }
    if (command == "REPORT") {
        return perform_report(engine, tokens);
    }
    if (command == "EXIT" || command == "QUIT") {
        return tokens.empty() ? "STOP" : "ERR SYNTAX";
    }
    return "ERR UNKNOWN_COMMAND";
}

}  // namespace

int main() {
    Repository repository;
    JournalLog journal;
    OperationEngine engine(repository, journal);
    string line;
    while (getline(cin, line)) {
        vector<string> tokens;
        tokenize_line(line, tokens);
        if (tokens.empty()) {
            continue;
        }
        const string command = upper_word(tokens[0]);
        vector<string> arguments(tokens.begin() + 1, tokens.end());
        const string output = dispatch(engine, command, arguments);
        if (output == "STOP") {
            break;
        }
        if (!output.empty()) {
            cout << output << "\n";
        }
    }
    return 0;
}
