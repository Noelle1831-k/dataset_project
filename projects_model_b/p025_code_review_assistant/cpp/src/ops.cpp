#include "common.hpp"
using namespace std;
using namespace engine;
namespace engine {

vector<string> OperationEngine::register_file(const Args &args) {
    lex_only(args, {"file", "lang", "loc"});
    FileRec record = dom_file(lex_required(args, "file"), lex_required(args, "lang"), lex_required(args, "loc"));
    reg_add_file(registry, record);
    journal.commit(registry);
    return {"OK REGISTER file=" + record.id + " open=0 risk=0 rev=" + to_string(journal.revision)};
}

vector<string> OperationEngine::raise_issue(const Args &args) {
    lex_only(args, {"issue", "file", "rule", "severity", "line"});
    string file_id = lex_required(args, "file");
    const FileRec &source = reg_file(registry, file_id);
    IssueRec record = dom_issue(lex_required(args, "issue"), file_id, lex_required(args, "rule"),
                                lex_required(args, "severity"), lex_required(args, "line"), source.loc);
    reg_add_issue(registry, record);
    journal.commit(registry);
    i64 weight = dom_weight(record.severity);
    return {"OK RAISE issue=" + record.id + " file=" + file_id + " weight=" + to_string(weight) +
            " rev=" + to_string(journal.revision)};
}

vector<string> OperationEngine::amend(const Args &args) {
    lex_only(args, {"issue", "severity", "line"});
    string issue_id = lex_required(args, "issue");
    if (!lex_has(args, "severity") && !lex_has(args, "line")) throw EngineError("ARG");
    IssueRec &record = reg_issue(registry, issue_id);
    const FileRec &source = reg_file(registry, record.file_id);
    if (lex_has(args, "severity")) record.severity = dom_severity(args.values.at("severity"));
    if (lex_has(args, "line")) record.line = dom_line(args.values.at("line"), source.loc);
    journal.commit(registry);
    return {"OK AMEND issue=" + issue_id + " severity=" + record.severity + " line=" +
            to_string(record.line) + " rev=" + to_string(journal.revision)};
}

vector<string> OperationEngine::remove(const Args &args) {
    lex_only(args, {"issue"});
    string issue_id = lex_required(args, "issue");
    reg_drop_issue(registry, issue_id);
    journal.commit(registry);
    return {"OK REMOVE issue=" + issue_id + " rev=" + to_string(journal.revision)};
}

vector<string> OperationEngine::rollback(const Args &args) {
    lex_only(args, {"rev"});
    i64 target = lex_int(lex_required(args, "rev"), 0, 1000000);
    registry = journal.restore(target);
    journal.commit(registry);
    return {"OK ROLLBACK target=" + to_string(target) + " rev=" + to_string(journal.revision)};
}
} // namespace engine
