#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
bool known_medium(const string& medium) {
    return medium == "food" || medium == "fashion" || medium == "tradition" || medium == "music";
}
}  // namespace

Status engine::dom_build(const Fields& fields, Item& item) {
    if (!lex_check_keys(fields, {"id", "region", "medium", "title", "score", "year", "tags"})) {
        return Status::BadArg;
    }
    for (const char* required : {"id", "region", "medium", "title", "score", "year"}) {
        if (fields.count(required) == 0) {
            return Status::BadArg;
        }
    }
    if (!known_medium(fields.at("medium"))) {
        return Status::BadArg;
    }
    Item built;
    if (!lex_slug(fields.at("id"), 16, built.ident) ||
        !lex_slug(fields.at("region"), 16, built.region) ||
        !lex_slug(fields.at("title"), 32, built.title) ||
        !lex_int(fields.at("score"), 0, 10000, built.score) ||
        !lex_int(fields.at("year"), 1000, 2100, built.year)) {
        return Status::BadArg;
    }
    built.medium = fields.at("medium");
    string tags = fields.count("tags") == 0 ? "-" : fields.at("tags");
    if (!lex_tags(tags, built.tags)) {
        return Status::BadArg;
    }
    item = built;
    return Status::Ok;
}

Status engine::dom_revise(const Item& source, const Fields& fields, Item& item) {
    if (!lex_check_keys(fields, {"id", "region", "medium", "title", "score", "year", "tags"})) {
        return Status::BadArg;
    }
    if (fields.count("id") == 0) {
        return Status::BadArg;
    }
    size_t changed = 0;
    for (const auto& entry : fields) {
        if (entry.first != "id") {
            changed += 1;
        }
    }
    if (changed == 0) {
        return Status::BadArg;
    }
    string ident;
    if (!lex_slug(fields.at("id"), 16, ident) || ident != source.ident) {
        return Status::BadArg;
    }
    Item revised = source;
    if (fields.count("region") != 0 && !lex_slug(fields.at("region"), 16, revised.region)) {
        return Status::BadArg;
    }
    if (fields.count("medium") != 0) {
        if (!known_medium(fields.at("medium"))) {
            return Status::BadArg;
        }
        revised.medium = fields.at("medium");
    }
    if (fields.count("title") != 0 && !lex_slug(fields.at("title"), 32, revised.title)) {
        return Status::BadArg;
    }
    if (fields.count("score") != 0 && !lex_int(fields.at("score"), 0, 10000, revised.score)) {
        return Status::BadArg;
    }
    if (fields.count("year") != 0 && !lex_int(fields.at("year"), 1000, 2100, revised.year)) {
        return Status::BadArg;
    }
    if (fields.count("tags") != 0 && !lex_tags(fields.at("tags"), revised.tags)) {
        return Status::BadArg;
    }
    item = revised;
    return Status::Ok;
}

string engine::dom_tag_text(const Item& item) {
    string text;
    for (size_t index = 0; index < item.tags.size(); ++index) {
        if (index != 0) {
            text += ",";
        }
        text += item.tags[index];
    }
    return text.empty() ? "-" : text;
}

string engine::dom_line(const Item& item) {
    ostringstream out;
    out << "ITEM id=" << item.ident << " region=" << item.region
        << " medium=" << item.medium << " title=" << item.title
        << " score=" << item.score << " year=" << item.year
        << " tags=" << dom_tag_text(item);
    return out.str();
}
