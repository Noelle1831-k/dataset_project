#include "common.hpp"

namespace engine {

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {}

OpResult OperationEngine::create(const Args &args) {
    if (!lex_clean_keys(args, {"id", "title", "theme", "text", "status"}) ||
        !lex_require(args, {"id", "title", "theme"})) {
        return err_result("ARG");
    }
    const std::string &id = args.values.at("id");
    const std::string &title = args.values.at("title");
    const std::string &theme = args.values.at("theme");
    const std::string *raw_text = lex_get(args, "text");
    const std::string *raw_status = lex_get(args, "status");
    const std::string status = raw_status == nullptr ? "active" : *raw_status;
    const std::string content = raw_text == nullptr ? "" : *raw_text;
    if (!lex_id_ok(id) || !lex_title_ok(title)) {
        return err_result("ARG");
    }
    if (!lex_theme_ok(theme) || !lex_status_ok(status)) {
        return err_result("DOMAIN");
    }
    if (!lex_text_ok(content)) {
        return err_result("RANGE");
    }
    if (registry_.get(id) != nullptr) {
        return err_result("EXISTS");
    }
    Document doc = dom_make(id, title, theme, dom_life_from(status), lex_decode(content));
    registry_.add(doc);
    std::ostringstream out;
    out << "OK CREATE id=" << doc.id << " rev=" << doc.revision
        << " chars=" << dom_chars(doc) << " words=" << dom_words(doc);
    return ok_result({out.str()});
}

OpResult OperationEngine::edit(const Args &args) {
    if (!lex_clean_keys(args, {"id", "mode", "text", "pos", "find", "with", "count"}) ||
        !lex_require(args, {"id", "mode"})) {
        return err_result("ARG");
    }
    Document *doc = registry_.get(args.values.at("id"));
    if (doc == nullptr) {
        return err_result("NOT_FOUND");
    }
    const std::string &mode = args.values.at("mode");
    if (mode != "append" && mode != "prepend" && mode != "insert" &&
        mode != "replace" && mode != "delete" && mode != "archive" &&
        mode != "unarchive") {
        return err_result("ARG");
    }
    if (doc->status == Lifecycle::Archived && mode != "unarchive") {
        return err_result("ARCHIVED");
    }
    std::string new_text = doc->text;
    Lifecycle new_status = doc->status;
    if (mode == "append" || mode == "prepend" || mode == "insert") {
        if (!lex_require(args, {"text"})) {
            return err_result("ARG");
        }
        const std::string &raw = args.values.at("text");
        if (!lex_text_ok(raw)) {
            return err_result("RANGE");
        }
        const std::string piece = lex_decode(raw);
        if (piece.empty()) {
            return err_result("ARG");
        }
        if (mode == "append") {
            new_text = doc->text + piece;
        } else if (mode == "prepend") {
            new_text = piece + doc->text;
        } else {
            const std::string *raw_pos = lex_get(args, "pos");
            i64 pos = 0;
            if (raw_pos == nullptr ||
                !lex_parse_int(*raw_pos, 0, static_cast<i64>(doc->text.size()), pos)) {
                return err_result("ARG");
            }
            new_text = doc->text.substr(0, static_cast<std::size_t>(pos)) + piece +
                doc->text.substr(static_cast<std::size_t>(pos));
        }
    } else if (mode == "replace") {
        if (!lex_require(args, {"find"}) ||
            args.values.find("with") == args.values.end()) {
            return err_result("ARG");
        }
        const std::string &raw_find = args.values.at("find");
        const std::string &raw_with = args.values.at("with");
        if (!lex_text_ok(raw_find) || !lex_text_ok(raw_with)) {
            return err_result("ARG");
        }
        const std::string find = lex_decode(raw_find);
        if (find.empty()) {
            return err_result("ARG");
        }
        std::size_t at = doc->text.find(find);
        if (at == std::string::npos) {
            return err_result("NO_MATCH");
        }
        new_text = doc->text.substr(0, at) + lex_decode(raw_with) +
            doc->text.substr(at + find.size());
    } else if (mode == "delete") {
        const std::string *raw_count = lex_get(args, "count");
        i64 count = 0;
        if (raw_count == nullptr ||
            !lex_parse_int(*raw_count, 1, static_cast<i64>(doc->text.size()), count)) {
            return err_result("RANGE");
        }
        new_text = doc->text.substr(0, doc->text.size() - static_cast<std::size_t>(count));
    } else if (mode == "archive") {
        if (doc->status == Lifecycle::Archived) {
            return err_result("ARCHIVED");
        }
        new_status = Lifecycle::Archived;
    } else {
        if (doc->status == Lifecycle::Active) {
            return err_result("ARG");
        }
        new_status = Lifecycle::Active;
    }
    if (new_text.size() > 240) {
        return err_result("RANGE");
    }
    journal_.record(*doc, mode);
    doc->text = new_text;
    doc->status = new_status;
    doc->revision += 1;
    std::ostringstream out;
    out << "OK EDIT id=" << doc->id << " mode=" << mode << " rev=" << doc->revision
        << " chars=" << dom_chars(*doc) << " words=" << dom_words(*doc)
        << " score=" << dom_score(*doc);
    return ok_result({out.str()});
}

OpResult OperationEngine::undo(const Args &args) {
    if (!lex_clean_keys(args, {"id", "steps"})) {
        return err_result("ARG");
    }
    if (!lex_require(args, {"id"})) {
        return err_result("ARG");
    }
    i64 steps = 1;
    const std::string *raw_steps = lex_get(args, "steps");
    if (raw_steps != nullptr && !lex_parse_int(*raw_steps, 1, 20, steps)) {
        return err_result("ARG");
    }
    Document *doc = registry_.get(args.values.at("id"));
    if (doc == nullptr) {
        return err_result("NOT_FOUND");
    }
    i64 replayed = journal_.undo(*doc, steps);
    if (replayed == 0) {
        return err_result("EMPTY");
    }
    std::ostringstream out;
    out << "OK UNDO id=" << doc->id << " rev=" << doc->revision
        << " chars=" << dom_chars(*doc) << " words=" << dom_words(*doc)
        << " score=" << dom_score(*doc);
    return ok_result({out.str()});
}

OpResult OperationEngine::remove(const Args &args) {
    if (!lex_clean_keys(args, {"id"}) || !lex_require(args, {"id"})) {
        return err_result("ARG");
    }
    const std::string &id = args.values.at("id");
    if (!registry_.remove(id)) {
        return err_result("NOT_FOUND");
    }
    journal_.discard(id);
    return ok_result({"OK REMOVE id=" + id});
}

}  // namespace engine
