#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const vector<string> &register_keys() {
    static const vector<string> keys = {"id", "lang", "tags", "score", "size"};
    return keys;
}

const vector<string> &update_allowed() {
    static const vector<string> keys = {"id", "score", "tags"};
    return keys;
}

const vector<string> &filter_keys() {
    static const vector<string> keys = {"lang", "tag", "min", "max", "sort", "order", "limit"};
    return keys;
}

const vector<string> &id_only() {
    static const vector<string> keys = {"id"};
    return keys;
}

const vector<string> &n_only() {
    static const vector<string> keys = {"n"};
    return keys;
}

const vector<string> &k_only() {
    static const vector<string> keys = {"k"};
    return keys;
}

const vector<string> &no_keys() {
    static const vector<string> keys;
    return keys;
}

Outcome ok(std::vector<std::string> lines) { return Outcome(Status::Ok, std::move(lines)); }

Outcome bad(Status status) { return Outcome(status); }

} // namespace

namespace engine {

const std::vector<std::string> &ops_verbs() {
    static const vector<string> verbs = {"REGISTER", "UPDATE", "REMOVE", "ROLLBACK",
                                         "FILTER", "LEADERBOARD", "REPORT"};
    return verbs;
}

int OperationEngine::replay_depth() const { return log_.depth(); }

Outcome OperationEngine::dispatch(const std::string &verb,
                                  const std::map<std::string, std::string> &fields) {
    if (verb == "REGISTER") {
        return do_register(fields);
    }
    if (verb == "UPDATE") {
        return do_update(fields);
    }
    if (verb == "REMOVE") {
        return do_remove(fields);
    }
    if (verb == "ROLLBACK") {
        return do_rollback(fields);
    }
    if (verb == "FILTER") {
        return do_filter(fields);
    }
    if (verb == "LEADERBOARD") {
        return do_leaderboard(fields);
    }
    if (verb == "REPORT") {
        return do_report(fields);
    }
    return bad(Status::Unknown);
}

Outcome OperationEngine::do_register(const std::map<std::string, std::string> &fields) {
    if (!lex_keys(fields, register_keys(), register_keys())) {
        return bad(Status::Syntax);
    }
    const string sid = fields.at("id");
    if (!dom_is_id(sid)) {
        return bad(Status::BadArg);
    }
    const string lang = fields.at("lang");
    if (!dom_is_lang(lang)) {
        return bad(Status::BadArg);
    }
    vector<string> tags;
    if (!dom_tags(fields.at("tags"), tags)) {
        return bad(Status::BadArg);
    }
    i64 score = 0;
    i64 size = 0;
    if (!lex_int(fields.at("score"), SCORE_MIN, SCORE_MAX, score)) {
        return bad(Status::BadArg);
    }
    if (!lex_int(fields.at("size"), SIZE_MIN, SIZE_CEIL, size)) {
        return bad(Status::BadArg);
    }
    if (store_.has(sid)) {
        return bad(Status::Exists);
    }
    store_.put(Snippet(sid, lang, tags, score, size, 1));
    log_.record("reg", sid, false, Snippet());
    return ok({"OK REGISTER id=" + sid + " v=1 total=" + to_string(store_.count())});
}

Outcome OperationEngine::do_update(const std::map<std::string, std::string> &fields) {
    if (!lex_keys(fields, update_allowed(), id_only())) {
        return bad(Status::Syntax);
    }
    if (fields.count("score") == 0 && fields.count("tags") == 0) {
        return bad(Status::Syntax);
    }
    const string sid = fields.at("id");
    if (!dom_is_id(sid)) {
        return bad(Status::BadArg);
    }
    Snippet current;
    if (!store_.fetch(sid, current)) {
        return bad(Status::NotFound);
    }
    i64 score = current.score;
    vector<string> tags = current.tags;
    if (fields.count("score") > 0) {
        if (!lex_int(fields.at("score"), SCORE_MIN, SCORE_MAX, score)) {
            return bad(Status::BadArg);
        }
    }
    if (fields.count("tags") > 0) {
        if (!dom_tags(fields.at("tags"), tags)) {
            return bad(Status::BadArg);
        }
    }
    log_.record("upd", sid, true, current);
    const i64 version = current.version + 1;
    store_.put(Snippet(sid, current.lang, tags, score, current.size, version));
    return ok({"OK UPDATE id=" + sid + " v=" + to_string(version) + " score=" + to_string(score) +
               " tags=" + dom_join(tags)});
}

Outcome OperationEngine::do_remove(const std::map<std::string, std::string> &fields) {
    if (!lex_keys(fields, id_only(), id_only())) {
        return bad(Status::Syntax);
    }
    const string sid = fields.at("id");
    if (!dom_is_id(sid)) {
        return bad(Status::BadArg);
    }
    Snippet current;
    if (!store_.fetch(sid, current)) {
        return bad(Status::NotFound);
    }
    log_.record("rm", sid, true, current);
    store_.remove(sid);
    return ok({"OK REMOVE id=" + sid + " total=" + to_string(store_.count())});
}

Outcome OperationEngine::do_rollback(const std::map<std::string, std::string> &fields) {
    if (!lex_keys(fields, n_only(), n_only())) {
        return bad(Status::Syntax);
    }
    i64 steps = 0;
    if (!lex_int(fields.at("n"), 1, ROLLBACK_MAX, steps)) {
        return bad(Status::BadArg);
    }
    if (log_.empty()) {
        return bad(Status::Empty);
    }
    if (steps > static_cast<i64>(log_.depth())) {
        return bad(Status::Range);
    }
    i64 applied = 0;
    for (i64 step = 0; step < steps; ++step) {
        JournalEntry entry;
        if (!log_.pop(entry)) {
            break;
        }
        if (entry.kind == "reg") {
            store_.remove(entry.sid);
        } else {
            store_.put(dom_restore(entry.snapshot));
        }
        applied += 1;
    }
    return ok({"OK ROLLBACK applied=" + to_string(applied) + " total=" + to_string(store_.count())});
}

Outcome OperationEngine::do_filter(const std::map<std::string, std::string> &fields) {
    if (!lex_keys(fields, filter_keys(), no_keys())) {
        return bad(Status::Syntax);
    }
    const string sort_key = fields.count("sort") > 0 ? fields.at("sort") : string("score");
    if (!dom_is_sort(sort_key)) {
        return bad(Status::BadArg);
    }
    const string order = fields.count("order") > 0 ? fields.at("order") : string("desc");
    if (!dom_is_order(order)) {
        return bad(Status::BadArg);
    }
    const string limit_text = fields.count("limit") > 0 ? fields.at("limit") : to_string(LIMIT_DEFAULT);
    i64 limit = 0;
    if (!lex_int(limit_text, 0, LIMIT_MAX, limit)) {
        return bad(Status::BadArg);
    }
    Query query;
    if (fields.count("lang") > 0) {
        query.lang = fields.at("lang");
        if (!dom_is_lang(query.lang)) {
            return bad(Status::BadArg);
        }
        query.has_lang = true;
    }
    if (fields.count("tag") > 0) {
        query.tag = fields.at("tag");
        if (!dom_is_tag(query.tag)) {
            return bad(Status::BadArg);
        }
        query.has_tag = true;
    }
    if (fields.count("min") > 0) {
        if (!lex_int(fields.at("min"), SCORE_MIN, SCORE_MAX, query.low)) {
            return bad(Status::BadArg);
        }
    }
    if (fields.count("max") > 0) {
        if (!lex_int(fields.at("max"), SCORE_MIN, SCORE_MAX, query.high)) {
            return bad(Status::BadArg);
        }
    }
    if (query.low > query.high) {
        return bad(Status::BadArg);
    }
    query.sort_key = sort_key;
    query.order = order;
    query.limit = static_cast<int>(limit);
    return ok(srch_filter(store_.records(), query));
}

Outcome OperationEngine::do_leaderboard(const std::map<std::string, std::string> &fields) {
    if (!lex_keys(fields, k_only(), k_only())) {
        return bad(Status::Syntax);
    }
    i64 top = 0;
    if (!lex_int(fields.at("k"), 1, 20, top)) {
        return bad(Status::BadArg);
    }
    return ok(srch_leaderboard(store_.records(), static_cast<int>(top)));
}

Outcome OperationEngine::do_report(const std::map<std::string, std::string> &fields) {
    if (!lex_keys(fields, no_keys(), no_keys())) {
        return bad(Status::Syntax);
    }
    return ok(met_report(store_));
}

} // namespace engine
