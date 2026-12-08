#include "common.hpp"

using namespace std;
using namespace engine;

static bool id_char(char ch) {
    return isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '-';
}

void Snippet::refresh() {
    score = score_for(title, body, desc, tags);
}

string Snippet::tags_text() const {
    if (tags.empty()) {
        return "-";
    }
    string joined;
    for (size_t index = 0; index < tags.size(); ++index) {
        if (index) {
            joined += ",";
        }
        joined += tags[index];
    }
    return joined;
}

string engine::validate_id(const string &value) {
    if (value.empty() || static_cast<int>(value.size()) > MAX_ID_LEN) {
        throw CommandError(Status::BadArg);
    }
    for (char ch : value) {
        if (!id_char(ch)) {
            throw CommandError(Status::BadArg);
        }
    }
    return value;
}

vector<string> engine::normalize_tags(const string &raw) {
    vector<string> pieces;
    size_t start = 0;
    while (true) {
        size_t comma = raw.find(',', start);
        if (comma == string::npos) {
            pieces.push_back(raw.substr(start));
            break;
        }
        pieces.push_back(raw.substr(start, comma - start));
        start = comma + 1;
    }
    if (static_cast<int>(pieces.size()) > MAX_TAGS) {
        throw CommandError(Status::BadArg);
    }
    vector<string> tags;
    for (string tag : pieces) {
        for (char &ch : tag) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        if (tag.empty() || static_cast<int>(tag.size()) > MAX_TAG_LEN) {
            throw CommandError(Status::BadArg);
        }
        for (char ch : tag) {
            if (!id_char(ch)) {
                throw CommandError(Status::BadArg);
            }
        }
        if (find(tags.begin(), tags.end(), tag) == tags.end()) {
            tags.push_back(tag);
        }
    }
    sort(tags.begin(), tags.end());
    return tags;
}

i64 engine::score_for(const string &title, const string &body, const string &desc,
                      const vector<string> &tags) {
    return 3LL * static_cast<i64>(title.size()) +
           2LL * static_cast<i64>(body.size()) +
           static_cast<i64>(desc.size()) +
           11LL * static_cast<i64>(tags.size());
}

Snippet engine::build_snippet(const string &id, const string &title,
                              const string &body, const string &desc,
                              const vector<string> &tags, i64 seq) {
    validate_id(id);
    token_text(title, 1, MAX_TITLE);
    token_text(body, 1, MAX_BODY);
    token_text(desc, 1, MAX_DESC);
    Snippet item;
    item.id = id;
    item.title = title;
    item.body = body;
    item.desc = desc;
    item.tags = tags;
    item.seq = seq;
    item.refresh();
    return item;
}
