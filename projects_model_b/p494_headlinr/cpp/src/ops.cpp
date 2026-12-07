#include "common.hpp"
using namespace std;
using namespace engine;

static bool exact_keys(const FieldMap& fields, initializer_list<const char*> names) {
    if (fields.size() != names.size()) return false;
    for (const char* name : names) {
        if (fields.count(name) == 0) return false;
    }
    return true;
}

static bool allowed_keys(const FieldMap& fields, initializer_list<const char*> names) {
    for (const auto& field : fields) {
        bool allowed = false;
        for (const char* name : names) allowed = allowed || field.first == name;
        if (!allowed) return false;
    }
    return true;
}

vector<string> Operations::publish(const FieldMap& fields) {
    if (!exact_keys(fields, {"id", "topic", "source", "quality", "length"})) {
        return {"ERR ARGS"};
    }
    if (!is_slug(fields.at("id")) || !is_slug(fields.at("topic")) || !is_slug(fields.at("source"))) {
        return {"ERR VALUE"};
    }
    i64 quality = 0;
    i64 length = 0;
    if (!parse_i64(fields.at("quality"), 0, 100, quality)
        || !parse_i64(fields.at("length"), 1, 100000, length)) {
        return {"ERR VALUE"};
    }
    if (registry->get(fields.at("id")) != nullptr) return {"ERR EXISTS"};
    Article article{fields.at("id"), fields.at("topic"), fields.at("source"), quality, length, 0};
    if (!valid_article(article)) return {"ERR VALUE"};
    journal->capture(*registry, preferences);
    registry->add(article);
    Article* saved = registry->get(article.id);
    return {"OK PUBLISH id=" + article.id + " seq=" + to_string(saved->seq)};
}

vector<string> Operations::revise(const FieldMap& fields) {
    if (fields.count("id") == 0 || fields.size() == 1
        || !allowed_keys(fields, {"id", "topic", "source", "quality", "length"})) {
        return {"ERR ARGS"};
    }
    const string& id = fields.at("id");
    if (!is_slug(id)) return {"ERR VALUE"};
    Article* article = registry->get(id);
    if (article == nullptr) return {"ERR NOT_FOUND"};
    string topic = fields.count("topic") != 0 ? fields.at("topic") : article->topic;
    string source = fields.count("source") != 0 ? fields.at("source") : article->source;
    i64 quality = article->quality;
    i64 length = article->length;
    if ((fields.count("topic") != 0 && !is_slug(topic))
        || (fields.count("source") != 0 && !is_slug(source))) {
        return {"ERR VALUE"};
    }
    if (fields.count("quality") != 0 && !parse_i64(fields.at("quality"), 0, 100, quality)) {
        return {"ERR VALUE"};
    }
    if (fields.count("length") != 0 && !parse_i64(fields.at("length"), 1, 100000, length)) {
        return {"ERR VALUE"};
    }
    journal->capture(*registry, preferences);
    article->topic = topic;
    article->source = source;
    article->quality = quality;
    article->length = length;
    return {"OK REVISE id=" + id + " quality=" + to_string(quality) + " length=" + to_string(length)};
}

vector<string> Operations::retract(const FieldMap& fields) {
    if (!exact_keys(fields, {"id"})) return {"ERR ARGS"};
    const string& id = fields.at("id");
    if (!is_slug(id)) return {"ERR VALUE"};
    if (registry->get(id) == nullptr) return {"ERR NOT_FOUND"};
    journal->capture(*registry, preferences);
    registry->remove(id);
    return {"OK RETRACT id=" + id};
}

vector<string> Operations::set_preference(const FieldMap& fields) {
    if (!exact_keys(fields, {"topic", "weight"})) return {"ERR ARGS"};
    if (!is_slug(fields.at("topic"))) return {"ERR VALUE"};
    i64 weight = 0;
    if (!parse_i64(fields.at("weight"), 0, 100, weight)) return {"ERR VALUE"};
    journal->capture(*registry, preferences);
    preferences[fields.at("topic")] = weight;
    return {"OK PREF topic=" + fields.at("topic") + " weight=" + to_string(weight)};
}
