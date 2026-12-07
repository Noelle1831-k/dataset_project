#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

Status lowerStatus(const string& text, string& status) {
    string lowered = text;
    for (char& ch : lowered) {
        if (ch >= 'A' && ch <= 'Z') ch = static_cast<char>(ch - 'A' + 'a');
    }
    if (lowered != "live" && lowered != "muted") return Status::BadArg;
    status = lowered;
    return Status::Ok;
}

}

namespace engine {
namespace dom {

Status parseStatus(const string& text, string& status) {
    return lowerStatus(text, status);
}

Status buildArticle(const Line& line, Article& article) {
    Status check = lex::checkKeys(
        line, {"id", "topic", "source", "score", "quality", "freshness", "status"},
        {"id", "topic", "source", "score", "quality", "freshness"});
    if (check != Status::Ok) return check;
    Article built;
    if (lex::readWord(line, "id", built.id) != Status::Ok) return Status::BadArg;
    if (lex::readWord(line, "topic", built.topic) != Status::Ok) return Status::BadArg;
    if (lex::readWord(line, "source", built.source) != Status::Ok) return Status::BadArg;
    i64 score = 0;
    i64 quality = 0;
    i64 freshness = 0;
    Status numeric = lex::readInt(line, "score", score, 0, 100);
    if (numeric != Status::Ok) return numeric;
    numeric = lex::readInt(line, "quality", quality, 0, 100);
    if (numeric != Status::Ok) return numeric;
    numeric = lex::readInt(line, "freshness", freshness, 0, 100);
    if (numeric != Status::Ok) return numeric;
    built.score = static_cast<int>(score);
    built.quality = static_cast<int>(quality);
    built.freshness = static_cast<int>(freshness);
    built.status = "live";
    if (line.fields.count("status") != 0U) {
        if (lowerStatus(line.fields.at("status"), built.status) != Status::Ok) {
            return Status::BadArg;
        }
    }
    article = built;
    return Status::Ok;
}

Status patchArticle(const Article& base, const Line& line, Article& article) {
    Status check = lex::checkKeys(
        line, {"id", "topic", "source", "score", "quality", "freshness", "status"}, {"id"});
    if (check != Status::Ok) return check;
    bool has_mutation = false;
    for (const char* key : {"topic", "source", "score", "quality", "freshness", "status"}) {
        if (line.fields.count(key) != 0U) has_mutation = true;
    }
    if (!has_mutation) return Status::BadArg;
    Article result = base;
    if (line.fields.count("topic") != 0U &&
        lex::readWord(line, "topic", result.topic) != Status::Ok) return Status::BadArg;
    if (line.fields.count("source") != 0U &&
        lex::readWord(line, "source", result.source) != Status::Ok) return Status::BadArg;
    for (const char* key : {"score", "quality", "freshness"}) {
        if (line.fields.count(key) == 0U) continue;
        i64 value = 0;
        Status numeric = lex::readInt(line, key, value, 0, 100);
        if (numeric != Status::Ok) return numeric;
        if (string(key) == "score") result.score = static_cast<int>(value);
        if (string(key) == "quality") result.quality = static_cast<int>(value);
        if (string(key) == "freshness") result.freshness = static_cast<int>(value);
    }
    if (line.fields.count("status") != 0U &&
        lowerStatus(line.fields.at("status"), result.status) != Status::Ok) {
        return Status::BadArg;
    }
    article = result;
    return Status::Ok;
}

Status buildPref(const Line& line, Pref& pref) {
    Status check = lex::checkKeys(line, {"user", "topic", "weight"}, {"user", "topic", "weight"});
    if (check != Status::Ok) return check;
    Pref built;
    if (lex::readWord(line, "user", built.user) != Status::Ok) return Status::BadArg;
    if (lex::readWord(line, "topic", built.topic) != Status::Ok) return Status::BadArg;
    i64 weight = 0;
    Status numeric = lex::readInt(line, "weight", weight, 0, 100);
    if (numeric != Status::Ok) return numeric;
    built.weight = static_cast<int>(weight);
    pref = built;
    return Status::Ok;
}

Status parseLimit(const Line& line, int& limit) {
    i64 value = 0;
    Status status = lex::readInt(line, "limit", value, 1, 20, false, 5);
    if (status != Status::Ok) return status;
    limit = static_cast<int>(value);
    return Status::Ok;
}

}
}
