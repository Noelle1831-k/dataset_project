#include "common.hpp"
using namespace std;
using namespace engine;

string engine::selector(const Args& args, const string& key, const string& fallback) {
    auto it = args.find(key);
    if (it == args.end()) return fallback;
    if (it->second == "*") return "*";
    return token_arg(args, key, fallback);
}

vector<const Note*> engine::scan_notes(const Registry& repo, const string& book,
                                       const string& kind, const string& tag,
                                       i64 minimum, i64 maximum) {
    vector<const Note*> rows;
    for (const auto& entry : repo.notes) {
        const Note& item = entry.second;
        if (book != "*" && item.book != book) continue;
        if (kind != "*" && item.kind != kind) continue;
        if (tag != "*" && find(item.tags.begin(), item.tags.end(), tag) == item.tags.end()) continue;
        if (item.words < minimum || item.words > maximum) continue;
        rows.push_back(&item);
    }
    return rows;
}

vector<const Note*> engine::order_notes(vector<const Note*> rows, const string& sort_key) {
    sort(rows.begin(), rows.end(), [&](const Note* left, const Note* right) {
        if (sort_key == "words_asc" && left->words != right->words) {
            return left->words < right->words;
        }
        if (sort_key == "words_desc" && left->words != right->words) {
            return left->words > right->words;
        }
        if (sort_key == "score_desc") {
            const i64 left_score = note_score(*left);
            const i64 right_score = note_score(*right);
            if (left_score != right_score) return left_score > right_score;
        }
        return left->nid < right->nid;
    });
    return rows;
}

vector<string> engine::query_filter(const Registry& repo, const Args& args) {
    allow_keys(args, {"mode", "book", "kind", "tag", "minwords", "maxwords", "sort", "limit"});
    const string book = selector(args, "book", "*");
    const string kind = enum_arg(args, "kind", {"*", "text", "image", "diagram"}, string("*"));
    const string tag = selector(args, "tag", "*");
    const i64 minimum = int_arg(args, "minwords", 0, 0, MAX_WORDS);
    const i64 maximum = int_arg(args, "maxwords", MAX_WORDS, 0, MAX_WORDS);
    if (minimum > maximum) throw Fault{Status::Range};
    const string sort_key = enum_arg(args, "sort", {"nid_asc", "words_asc", "words_desc", "score_desc"}, string("nid_asc"));
    const i64 limit = int_arg(args, "limit", 10, 0, 1000);
    if (book != "*" && repo.find_book(book) == nullptr) throw Fault{Status::NotFound};
    vector<const Note*> found = order_notes(scan_notes(repo, book, kind, tag, minimum, maximum), sort_key);
    const size_t shown = min(static_cast<size_t>(limit), found.size());
    vector<string> lines = {"RESULT mode=filter count=" + to_string(shown) + " total=" + to_string(found.size())};
    for (size_t i = 0; i < shown; ++i) {
        const Note& item = *found[i];
        lines.push_back("NOTE nid=" + item.nid + " book=" + item.book + " kind=" + item.kind +
                        " words=" + to_string(item.words) + " tags=" + format_tags(item.tags) +
                        " bookmark=" + to_string(item.bookmark) + " highlight=" + to_string(item.highlight) +
                        " score=" + to_string(note_score(item)));
    }
    return lines;
}

vector<string> engine::query_top(const Registry& repo, const Args& args) {
    allow_keys(args, {"mode", "book", "kind", "limit"});
    const string book = selector(args, "book", "*");
    const string kind = enum_arg(args, "kind", {"*", "text", "image", "diagram"}, string("*"));
    const i64 limit = int_arg(args, "limit", 5, 0, 1000);
    if (book != "*" && repo.find_book(book) == nullptr) throw Fault{Status::NotFound};
    vector<const Note*> found = order_notes(scan_notes(repo, book, kind, "*", 0, MAX_WORDS), "score_desc");
    const size_t shown = min(static_cast<size_t>(limit), found.size());
    vector<string> lines = {"RESULT mode=top count=" + to_string(shown) + " total=" + to_string(found.size())};
    for (size_t i = 0; i < shown; ++i) {
        const Note& item = *found[i];
        lines.push_back("RANK rank=" + to_string(i + 1) + " nid=" + item.nid +
                        " book=" + item.book + " score=" + to_string(note_score(item)) +
                        " words=" + to_string(item.words));
    }
    return lines;
}
