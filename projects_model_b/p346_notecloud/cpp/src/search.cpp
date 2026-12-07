#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const vector<string> kFilterKeys = {"nb", "tag", "minw", "maxw", "pinned",
                                    "sort", "top"};

bool tag_ok(const string& value) {
    if (value.empty() || value.size() > 12) {
        return false;
    }
    for (char ch : value) {
        bool alpha = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

vector<const Note*> collect(Registry& reg, i64 nb_id, const string& tag,
                            bool has_tag, i64 minw, i64 maxw, i64 pinned) {
    vector<const Note*> kept;
    for (const Note* note : reg.notes_in(nb_id)) {
        if (has_tag) {
            if (find(note->tags.begin(), note->tags.end(), tag) == note->tags.end()) {
                continue;
            }
        }
        if (note->words < minw || note->words > maxw) {
            continue;
        }
        if (pinned >= 0 && note->pinned != pinned) {
            continue;
        }
        kept.push_back(note);
    }
    return kept;
}

void order_notes(vector<const Note*>& rows, const string& mode) {
    if (mode == "id") {
        sort(rows.begin(), rows.end(), [](const Note* left, const Note* right) {
            return left->id < right->id;
        });
        return;
    }
    if (mode == "title") {
        sort(rows.begin(), rows.end(), [](const Note* left, const Note* right) {
            if (left->title != right->title) {
                return left->title < right->title;
            }
            return left->id < right->id;
        });
        return;
    }
    sort(rows.begin(), rows.end(), [](const Note* left, const Note* right) {
        if (left->words != right->words) {
            return left->words > right->words;
        }
        if (left->title != right->title) {
            return left->title < right->title;
        }
        return left->id < right->id;
    });
}

}  // namespace

vector<string> engine::evaluate_filter(Registry& reg, const Params& params) {
    reject_unknown(params, kFilterKeys);
    if (params.find("nb") == params.end()) {
        throw ProtocolError("ARGS");
    }
    i64 nb_id = decode_int(params.at("nb"));
    i64 minw = int_param(params, "minw", kFilterKeys, false, 0);
    i64 maxw = int_param(params, "maxw", kFilterKeys, false, kWordsMax);
    i64 pinned = int_param(params, "pinned", kFilterKeys, false, -1);
    i64 top = int_param(params, "top", kFilterKeys, false, 0);
    string sort_mode = params.count("sort") ? params.at("sort") : string("words");
    if (reg.notebook(nb_id) == nullptr) {
        throw ProtocolError("NO_NB");
    }
    string tag = params.count("tag") ? params.at("tag") : string();
    bool has_tag = params.count("tag") > 0;
    if (has_tag && !tag_ok(tag)) {
        throw ProtocolError("VALUE");
    }
    if (find(kSortKeys.begin(), kSortKeys.end(), sort_mode) == kSortKeys.end()) {
        throw ProtocolError("VALUE");
    }
    check_words(minw);
    check_words(maxw);
    if (minw > maxw) {
        throw ProtocolError("ARGS");
    }
    if (pinned < -1 || pinned > 1) {
        throw ProtocolError("VALUE");
    }
    if (top < 0 || top > 200) {
        throw ProtocolError("VALUE");
    }
    vector<const Note*> rows = collect(reg, nb_id, tag, has_tag, minw, maxw, pinned);
    order_notes(rows, sort_mode);
    if (top > 0 && static_cast<i64>(rows.size()) > top) {
        rows.resize(static_cast<size_t>(top));
    }
    vector<string> lines;
    lines.push_back("OK FILTER " + to_string(rows.size()));
    for (const Note* note : rows) {
        lines.push_back(note_row(*note));
    }
    return lines;
}
