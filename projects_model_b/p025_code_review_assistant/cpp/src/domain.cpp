#include "common.hpp"
using namespace std;
using namespace engine;
namespace engine {

static bool lang_known(const string &lang) {
    return lang == "py" || lang == "js" || lang == "cpp" || lang == "c";
}

i64 dom_weight(const string &severity) {
    if (severity == "LOW") return 10;
    if (severity == "MEDIUM") return 25;
    if (severity == "HIGH") return 50;
    if (severity == "CRITICAL") return 90;
    throw EngineError("ARG");
}

FileRec dom_file(const string &id, const string &lang, const string &loc) {
    if (!lex_id(id)) throw EngineError("ARG");
    if (!lang_known(lang)) throw EngineError("ARG");
    return FileRec{id, lang, lex_int(loc, 1, 1000000)};
}

IssueRec dom_issue(const string &id, const string &file_id, const string &rule,
                   const string &severity, const string &line, i64 file_loc) {
    if (!lex_id(id) || !lex_id(file_id)) throw EngineError("ARG");
    if (!lex_rule(rule)) throw EngineError("ARG");
    dom_weight(severity);
    i64 number = lex_int(line, 1, 1000000);
    if (number > file_loc) throw EngineError("RANGE");
    return IssueRec{id, file_id, rule, severity, number};
}

string dom_severity(const string &value) {
    dom_weight(value);
    return value;
}

i64 dom_line(const string &value, i64 file_loc) { return lex_int(value, 1, file_loc); }
} // namespace engine
