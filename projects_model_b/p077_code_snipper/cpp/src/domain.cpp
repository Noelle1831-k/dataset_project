#include "common.hpp"

using namespace std;
using namespace engine;

static const vector<string> LANGUAGES = {
    "c", "cpp", "cs", "go", "java", "js", "php", "py", "rb", "rs", "ts"
};

string engine::normalize_tags(const string &raw) {
    if (raw.empty() || raw == "-") return "";
    vector<string> pieces;
    string current;
    for (char ch : raw) {
        if (ch == ',') {
            pieces.push_back(current);
            current.clear();
        } else {
            current.push_back(ch);
        }
    }
    pieces.push_back(current);
    if (pieces.empty() || static_cast<int>(pieces.size()) > MAX_TAGS) fail(Status::BadTags);
    for (const string &tag : pieces) {
        if (tag.empty() || static_cast<int>(tag.size()) > TAG_MAX) fail(Status::BadTags);
        for (unsigned char ch : tag) {
            if (!isalnum(ch) && ch != '_' && ch != '-') fail(Status::BadTags);
        }
    }
    sort(pieces.begin(), pieces.end());
    if (adjacent_find(pieces.begin(), pieces.end()) != pieces.end()) fail(Status::BadTags);
    string joined;
    for (size_t index = 0; index < pieces.size(); ++index) {
        if (index > 0) joined.push_back(',');
        joined += pieces[index];
    }
    return joined;
}

string engine::validate_lang(const string &raw) {
    string lang = raw;
    transform(lang.begin(), lang.end(), lang.begin(), [](unsigned char ch) { return tolower(ch); });
    if (find(LANGUAGES.begin(), LANGUAGES.end(), lang) == LANGUAGES.end()) fail(Status::BadLang);
    return lang;
}

string engine::validate_title(const string &raw) {
    if (raw.empty() || static_cast<int>(raw.size()) > TITLE_MAX) fail(Status::BadArg);
    for (unsigned char ch : raw) {
        if (!isalnum(ch) && string("_.:+-/").find(ch) == string::npos) fail(Status::BadArg);
    }
    return raw;
}

Snippet engine::build_snippet(const Fields &fields, i64 ident) {
    reject_unknown(fields, {"id", "lang", "title", "tags", "lines", "quality"});
    require_fields(fields, {"lang", "title", "tags", "lines", "quality"});
    Snippet snippet;
    snippet.ident = ident;
    snippet.lang = validate_lang(fields.at("lang"));
    snippet.title = validate_title(fields.at("title"));
    snippet.tags = normalize_tags(fields.at("tags"));
    snippet.lines = get_int(fields, "lines", 0, MAX_LINES);
    snippet.quality = static_cast<int>(get_int(fields, "quality", 0, 100));
    return snippet;
}

Snippet engine::apply_update(const Snippet &old, const Fields &fields) {
    reject_unknown(fields, {"lang", "title", "tags", "lines", "quality"});
    if (fields.values.empty()) fail(Status::BadArg);
    Snippet fresh = old;
    if (fields.has("lang")) fresh.lang = validate_lang(fields.at("lang"));
    if (fields.has("title")) fresh.title = validate_title(fields.at("title"));
    if (fields.has("tags")) fresh.tags = normalize_tags(fields.at("tags"));
    if (fields.has("lines")) fresh.lines = get_int(fields, "lines", 0, MAX_LINES);
    if (fields.has("quality")) fresh.quality = static_cast<int>(get_int(fields, "quality", 0, 100));
    return fresh;
}

vector<string> engine::tag_list(const Snippet &snippet) {
    vector<string> result;
    if (snippet.tags.empty()) return result;
    string current;
    for (char ch : snippet.tags) {
        if (ch == ',') {
            result.push_back(current);
            current.clear();
        } else {
            current.push_back(ch);
        }
    }
    result.push_back(current);
    return result;
}
