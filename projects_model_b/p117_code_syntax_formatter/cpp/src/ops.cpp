#include "common.hpp"

using namespace std;
using namespace engine;

Document OperationEngine::required(const string& ident) {
    const Document* document = registry_.find(ident);
    if (document == nullptr) throw EngineError("NOT_FOUND");
    return clone_document(*document);
}

Document OperationEngine::register_document(const string& ident, const string& lang,
                                             int indent, const string& code) {
    if (registry_.exists(ident)) throw EngineError("EXISTS");
    Document document;
    try {
        document = build_document(ident, lang, indent, code);
    } catch (const EngineError&) {
        throw EngineError("ARG");
    }
    registry_.add(document);
    journal_.forget(ident);
    return document;
}

Document OperationEngine::update(const string& ident, const optional<string>& code,
                                 const optional<int>& indent) {
    Document current = required(ident);
    Document candidate;
    try {
        candidate = update_document(current, code, indent);
    } catch (const EngineError&) {
        throw EngineError("ARG");
    }
    journal_.record(current);
    registry_.put(candidate);
    return candidate;
}

pair<Document, vector<string>> OperationEngine::format_document(const string& ident) {
    Document current = required(ident);
    FormatResult rendered = format_source(current.code, current.indent);
    current.lines = static_cast<int>(rendered.lines.size());
    current.depth = rendered.depth;
    current.score = rendered.score;
    current.status = "FORMATTED";
    current.grade = classify(current.score);
    current.revision += 1;
    journal_.record(required(ident));
    registry_.put(current);
    return {current, rendered.lines};
}

Document OperationEngine::remove(const string& ident) {
    Document current = required(ident);
    Document removed = clone_document(current);
    removed.revision += 1;
    journal_.record(current);
    registry_.remove(ident);
    return removed;
}

pair<Document, int> OperationEngine::rollback(const string& ident, int steps) {
    Document target = journal_.rewind(ident, steps);
    const Document* current = registry_.find(ident);
    target.revision = current == nullptr ? target.revision + 1 : current->revision + 1;
    registry_.put(target);
    return {target, steps};
}

vector<string> OperationEngine::leaderboard(int limit, const optional<string>& lang,
                                            const optional<string>& grade) {
    vector<Document> rows = select_documents(registry_.all(), lang, grade);
    GradeStats stats = summarize(rows);
    rows = rank_documents(rows);
    rows = take_top(rows, limit);
    return render_leaderboard(rows, stats);
}
