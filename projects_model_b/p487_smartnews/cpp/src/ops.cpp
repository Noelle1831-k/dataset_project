#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

Response fail(Status status) {
    Response response;
    response.status = status;
    return response;
}

Response succeed(vector<string> lines) {
    Response response;
    response.status = Status::Ok;
    response.lines = std::move(lines);
    return response;
}

}

namespace engine {

Response OperationEngine::dispatch(const Line& line) {
    if (line.command == "REGISTER") return registerArticle(line);
    if (line.command == "UPDATE") return updateArticle(line);
    if (line.command == "REMOVE") return removeArticle(line);
    if (line.command == "PREF") return setPref(line);
    if (line.command == "RECOMMEND") return recommend(line);
    if (line.command == "FILTER") return filter(line);
    if (line.command == "INSPECT") return inspect(line);
    if (line.command == "REPORT") return report(line);
    if (line.command == "ROLLBACK") return rollback(line);
    return fail(Status::Syntax);
}

Response OperationEngine::registerArticle(const Line& line) {
    Article article;
    Status status = dom::buildArticle(line, article);
    if (status != Status::Ok) return fail(status);
    if (registry_.find(article.id) != nullptr) return fail(Status::Duplicate);
    journal_.capture(registry_);
    registry_.add(article);
    return succeed({"OK REGISTER id=" + article.id +
                    " articles=" + to_string(registry_.articleCount())});
}

Response OperationEngine::updateArticle(const Line& line) {
    Status status = lex::checkKeys(
        line, {"id", "topic", "source", "score", "quality", "freshness", "status"}, {"id"});
    if (status != Status::Ok) return fail(status);
    string id;
    if (lex::readWord(line, "id", id) != Status::Ok) return fail(Status::BadArg);
    const Article* found = registry_.find(id);
    if (found == nullptr) return fail(Status::NotFound);
    Article patched;
    status = dom::patchArticle(*found, line, patched);
    if (status != Status::Ok) return fail(status);
    journal_.capture(registry_);
    registry_.replace(patched);
    return succeed({"OK UPDATE id=" + patched.id});
}

Response OperationEngine::removeArticle(const Line& line) {
    Status status = lex::checkKeys(line, {"id"}, {"id"});
    if (status != Status::Ok) return fail(status);
    string id;
    if (lex::readWord(line, "id", id) != Status::Ok) return fail(Status::BadArg);
    const Article* found = registry_.find(id);
    if (found == nullptr) return fail(Status::NotFound);
    journal_.capture(registry_);
    registry_.remove(id);
    return succeed({"OK REMOVE id=" + id +
                    " articles=" + to_string(registry_.articleCount())});
}

Response OperationEngine::setPref(const Line& line) {
    Pref pref;
    Status status = dom::buildPref(line, pref);
    if (status != Status::Ok) return fail(status);
    journal_.capture(registry_);
    registry_.setPref(pref);
    return succeed({"OK PREF user=" + pref.user + " topic=" + pref.topic +
                    " weight=" + to_string(pref.weight)});
}

Response OperationEngine::recommend(const Line& line) {
    Status status = lex::checkKeys(line, {"user", "limit"}, {"user"});
    if (status != Status::Ok) return fail(status);
    string user;
    if (lex::readWord(line, "user", user) != Status::Ok) return fail(Status::BadArg);
    if (!registry_.hasUser(user)) return fail(Status::Empty);
    int limit = 0;
    status = dom::parseLimit(line, limit);
    if (status != Status::Ok) return fail(status);
    vector<Ranked> ranked = srch::rankRecommendations(
        registry_.listArticles(), registry_.listPrefs(), user, limit);
    vector<string> lines;
    lines.push_back("RECOMMEND count=" + to_string(ranked.size()));
    for (size_t index = 0; index < ranked.size(); ++index) {
        lines.push_back("RANK rank=" + to_string(index + 1) + " id=" + ranked[index].article.id +
                        " relevance=" + to_string(ranked[index].relevance));
    }
    return succeed(lines);
}

Response OperationEngine::filter(const Line& line) {
    Status status = lex::checkKeys(line, {"topic", "source", "status", "min_score"}, {});
    if (status != Status::Ok) return fail(status);
    FilterSpec spec;
    if (line.fields.count("topic") != 0U) {
        status = lex::readWord(line, "topic", spec.topic);
        if (status != Status::Ok) return fail(status);
        spec.has_topic = true;
    }
    if (line.fields.count("source") != 0U) {
        status = lex::readWord(line, "source", spec.source);
        if (status != Status::Ok) return fail(status);
        spec.has_source = true;
    }
    if (line.fields.count("status") != 0U) {
        status = dom::parseStatus(line.fields.at("status"), spec.status);
        if (status != Status::Ok) return fail(status);
        spec.has_status = true;
    }
    i64 minimum = 0;
    status = lex::readInt(line, "min_score", minimum, 0, 100, false, 0);
    if (status != Status::Ok) return fail(status);
    spec.min_score = static_cast<int>(minimum);
    vector<Article> rows = srch::filterArticles(registry_.listArticles(), spec);
    vector<string> lines;
    lines.push_back("FILTER count=" + to_string(rows.size()));
    for (const Article& article : rows) {
        lines.push_back("ITEM id=" + article.id + " topic=" + article.topic +
                        " source=" + article.source + " score=" + to_string(article.score) +
                        " quality=" + to_string(article.quality) +
                        " freshness=" + to_string(article.freshness) +
                        " status=" + article.status);
    }
    return succeed(lines);
}

Response OperationEngine::inspect(const Line& line) {
    Status status = lex::checkKeys(line, {"id"}, {"id"});
    if (status != Status::Ok) return fail(status);
    string id;
    if (lex::readWord(line, "id", id) != Status::Ok) return fail(Status::BadArg);
    const Article* found = registry_.find(id);
    if (found == nullptr) return fail(Status::NotFound);
    return succeed({met::formatArticle(*found)});
}

Response OperationEngine::report(const Line& line) {
    Status status = lex::checkKeys(line, {}, {});
    if (status != Status::Ok) return fail(status);
    return succeed(met::reportLines(registry_));
}

Response OperationEngine::rollback(const Line& line) {
    Status status = lex::checkKeys(line, {"n"}, {});
    if (status != Status::Ok) return fail(status);
    i64 amount = 1;
    status = lex::readInt(line, "n", amount, 1, 64, false, 1);
    if (status != Status::Ok) return fail(status);
    Registry state;
    int restored = 0;
    status = journal_.rollback(static_cast<int>(amount), state, restored);
    if (status != Status::Ok) return fail(status);
    registry_ = state;
    return succeed({"OK ROLLBACK restored=" + to_string(restored) +
                    " remaining=" + to_string(journal_.size()) +
                    " articles=" + to_string(registry_.articleCount()) +
                    " prefs=" + to_string(registry_.prefCount())});
}

}
