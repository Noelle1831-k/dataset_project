#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
bool blank_line(const string& line) {
    for (char character : line) {
        if (!isspace(static_cast<unsigned char>(character))) return false;
    }
    return true;
}

CommandResult handle_command(const string& command, const Params& params, OperationEngine& engine) {
    if (command == "EXIT" || command == "QUIT") {
        require_keys(params, {});
        return CommandResult{{}, true};
    }
    if (command == "REGISTER") {
        require_keys(params, {"id", "lang", "indent", "code"}, {"id", "lang", "indent", "code"});
        Document document = engine.register_document(
            parse_id(params.at("id")), parse_lang(params.at("lang")),
            parse_integer(params.at("indent"), 2, 8), parse_code(params.at("code")));
        return CommandResult{{"OK REGISTER id=" + document.ident + " lang=" + document.lang
                              + " indent=" + to_string(document.indent) + " rev="
                              + to_string(document.revision)}, false};
    }
    if (command == "UPDATE") {
        require_keys(params, {"id", "code", "indent"}, {"id"});
        if (params.count("code") == 0 && params.count("indent") == 0) {
            throw EngineError("ARG");
        }
        optional<string> code;
        optional<int> indent;
        if (params.count("code") != 0) code = parse_code(params.at("code"));
        if (params.count("indent") != 0) indent = parse_integer(params.at("indent"), 2, 8);
        Document document = engine.update(parse_id(params.at("id")), code, indent);
        return CommandResult{{"OK UPDATE id=" + document.ident + " rev="
                              + to_string(document.revision)}, false};
    }
    if (command == "FORMAT") {
        require_keys(params, {"id"}, {"id"});
        auto result = engine.format_document(parse_id(params.at("id")));
        return CommandResult{render_format(result.first, result.second), false};
    }
    if (command == "REMOVE") {
        require_keys(params, {"id"}, {"id"});
        Document document = engine.remove(parse_id(params.at("id")));
        return CommandResult{{"OK REMOVE id=" + document.ident + " rev="
                              + to_string(document.revision)}, false};
    }
    if (command == "ROLLBACK") {
        require_keys(params, {"id", "steps"}, {"id"});
        const int steps = params.count("steps") != 0 ? parse_steps(params.at("steps")) : 1;
        auto result = engine.rollback(parse_id(params.at("id")), steps);
        return CommandResult{{"OK ROLLBACK id=" + result.first.ident + " rev="
                              + to_string(result.first.revision) + " steps="
                              + to_string(result.second)}, false};
    }
    if (command == "LEADERBOARD") {
        require_keys(params, {"limit", "lang", "grade"});
        const int limit = params.count("limit") != 0
                              ? parse_integer(params.at("limit"), 1, 10) : 3;
        optional<string> lang;
        optional<string> grade;
        if (params.count("lang") != 0) lang = parse_lang(params.at("lang"));
        if (params.count("grade") != 0) {
            string value = params.at("grade");
            for (char& character : value) character = static_cast<char>(toupper(character));
            if (value != "CLEAN" && value != "WARN" && value != "COMPLEX" && value != "RAW") {
                throw EngineError("ARG");
            }
            grade = value;
        }
        return CommandResult{engine.leaderboard(limit, lang, grade), false};
    }
    throw EngineError("UNKNOWN_CMD");
}
} // namespace

int main() {
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        if (blank_line(line)) continue;
        CommandResult result;
        try {
            string command;
            Params params = parse_line(line, command);
            result = handle_command(command, params, engine);
        } catch (const EngineError& error) {
            cout << "ERR " << error.code << '\n';
            continue;
        } catch (const exception&) {
            cout << "ERR ARG\n";
            continue;
        }
        for (const string& output : result.lines) cout << output << '\n';
        if (result.stop) break;
    }
    return 0;
}
