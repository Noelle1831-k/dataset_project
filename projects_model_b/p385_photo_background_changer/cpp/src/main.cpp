#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

string status_code(Status status) {
    switch (status) {
        case Status::Syntax: return "SYNTAX";
        case Status::BadArg: return "ARG";
        case Status::Range: return "RANGE";
        case Status::Duplicate: return "DUP_ID";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        case Status::Version: return "VERSION";
        default: return "SYNTAX";
    }
}

Status handle_report(const map<string, string> &pairs, Registry &registry,
                     vector<string> &lines) {
    Status status = lex_check_keys(pairs, {"id"});
    if (status != Status::Ok) return status;
    auto found = pairs.find("id");
    if (found == pairs.end()) {
        lines.push_back(met_summary_line(reg_all(registry)));
        return Status::Ok;
    }
    if (!lex_identifier(found->second)) return Status::BadArg;
    const Photo *photo = reg_get(registry, found->second);
    if (photo == nullptr) return Status::NotFound;
    lines.push_back(met_report_line(*photo));
    return Status::Ok;
}

Status dispatch(const ParsedLine &parsed, Registry &registry, Journal &journal,
                vector<string> &lines, bool &stop) {
    const string &command = parsed.command;
    stop = false;
    if (command == "EXIT" || command == "QUIT") {
        if (!parsed.pairs.empty()) return Status::Syntax;
        stop = true;
        return Status::Ok;
    }
    if (command == "REGISTER" || command == "MASK" || command == "REPLACE" ||
        command == "REFINE" || command == "ROLLBACK") {
        OperationResult result;
        if (command == "REGISTER") {
            result = ops_register(registry, journal, parsed.pairs);
        } else if (command == "MASK") {
            result = ops_mask(registry, journal, parsed.pairs);
        } else if (command == "REPLACE") {
            result = ops_replace(registry, journal, parsed.pairs);
        } else if (command == "REFINE") {
            result = ops_refine(registry, journal, parsed.pairs);
        } else {
            result = ops_rollback(registry, journal, parsed.pairs);
        }
        if (result.status != Status::Ok) return result.status;
        lines = std::move(result.lines);
        return Status::Ok;
    }
    if (command == "FILTER") {
        size_t count = 0;
        vector<Photo> rows;
        Status status = srch_filter(reg_all(registry), parsed.pairs, count, rows);
        if (status != Status::Ok) return status;
        lines.push_back("OK FILTER count=" + to_string(count));
        for (const Photo &photo : rows) lines.push_back(srch_row_line(photo));
        return Status::Ok;
    }
    if (command == "REPORT") {
        return handle_report(parsed.pairs, registry, lines);
    }
    return Status::Syntax;
}

}  // namespace

int main() {
    Registry registry;
    Journal journal;
    string line;
    while (getline(cin, line)) {
        if (lex_blank(line)) continue;
        ParsedLine parsed;
        Status status = lex_tokenize(line, parsed);
        if (status != Status::Ok) {
            cout << "ERR " << status_code(status) << '\n';
            continue;
        }
        vector<string> lines;
        bool stop = false;
        status = dispatch(parsed, registry, journal, lines, stop);
        if (status != Status::Ok) {
            cout << "ERR " << status_code(status) << '\n';
            continue;
        }
        for (const string &output : lines) cout << output << '\n';
        if (stop) break;
    }
    return 0;
}
