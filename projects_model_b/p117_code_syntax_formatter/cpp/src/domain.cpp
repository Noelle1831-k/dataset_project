#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
const string kLangs[] = {"py", "js", "cpp", "c"};
}

Document engine::clone_document(const Document& document) {
    return Document{
        document.ident, document.lang, document.indent, document.code,
        document.revision, document.status, document.score,
        document.lines, document.depth, document.grade,
    };
}

string engine::classify(int score) {
    if (score >= 80) return "CLEAN";
    if (score >= 50) return "WARN";
    return "COMPLEX";
}

void engine::validate_document(const Document& document) {
    if (document.ident.empty() || document.ident.size() > static_cast<size_t>(kMaxId)) {
        throw EngineError("ARG");
    }
    bool known_lang = false;
    for (const string& lang : kLangs) {
        if (document.lang == lang) known_lang = true;
    }
    if (!known_lang) throw EngineError("ARG");
    if (document.indent < 2 || document.indent > 8) throw EngineError("ARG");
    if (document.code.empty() || document.code.size() > static_cast<size_t>(kMaxCode)) {
        throw EngineError("ARG");
    }
    if (document.revision < 1) throw EngineError("ARG");
}

Document engine::build_document(const string& ident, const string& lang,
                                int indent, const string& code) {
    Document document;
    document.ident = ident;
    document.lang = lang;
    document.indent = indent;
    document.code = code;
    validate_document(document);
    return document;
}

Document engine::update_document(Document document, const optional<string>& code,
                                 const optional<int>& indent) {
    const string next_code = code.has_value() ? code.value() : document.code;
    const int next_indent = indent.has_value() ? indent.value() : document.indent;
    if (next_indent < 2 || next_indent > 8) throw EngineError("ARG");
    if (next_code.empty() || next_code.size() > static_cast<size_t>(kMaxCode)) {
        throw EngineError("ARG");
    }
    document.code = next_code;
    document.indent = next_indent;
    document.revision += 1;
    document.status = "RAW";
    document.score = 0;
    document.lines = 0;
    document.depth = 0;
    document.grade = "RAW";
    validate_document(document);
    return document;
}
