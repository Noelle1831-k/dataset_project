#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const vector<string> kReportKeys = {"nb"};

struct Stats {
    i64 count = 0;
    i64 total = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 pinned = 0;
};

Stats summarize(const vector<const Note*>& rows) {
    Stats stats;
    vector<i64> words;
    for (const Note* note : rows) {
        stats.total += note->words;
        words.push_back(note->words);
        if (note->pinned == 1) {
            stats.pinned += 1;
        }
    }
    sort(words.begin(), words.end());
    stats.count = static_cast<i64>(rows.size());
    stats.mean = stats.count == 0 ? 0 : stats.total / stats.count;
    stats.median = lower_median(words);
    return stats;
}

void tag_profile(const vector<const Note*>& rows, string& top_tag, i64& distinct) {
    map<string, i64> counts;
    for (const Note* note : rows) {
        for (const string& tag : note->tags) {
            counts[tag] += 1;
        }
    }
    top_tag = "-";
    distinct = static_cast<i64>(counts.size());
    i64 best = -1;
    for (const auto& item : counts) {
        if (item.second > best) {
            best = item.second;
            top_tag = item.first;
        }
    }
    if (counts.empty()) {
        top_tag = "-";
    }
}

}  // namespace

vector<string> engine::build_report(Registry& reg, const Params& params) {
    reject_unknown(params, kReportKeys);
    bool scoped = params.count("nb") > 0;
    i64 nb_id = 0;
    if (scoped) {
        nb_id = decode_int(params.at("nb"));
        if (reg.notebook(nb_id) == nullptr) {
            throw ProtocolError("NO_NB");
        }
    }
    vector<const Note*> rows;
    vector<Note*> owned = scoped ? reg.notes_in(nb_id) : reg.live_notes();
    for (const Note* note : owned) {
        rows.push_back(note);
    }
    Stats stats = summarize(rows);
    string top_tag;
    i64 distinct = 0;
    tag_profile(rows, top_tag, distinct);
    string label = scoped ? to_string(nb_id) : string("ALL");
    string line = "OK REPORT nb=" + label + " notes=" + to_string(stats.count) +
                  " words=" + to_string(stats.total) + " mean=" + to_string(stats.mean) +
                  " median=" + to_string(stats.median) + " pinned=" + to_string(stats.pinned) +
                  " top_tag=" + top_tag + " ntags=" + to_string(distinct) +
                  " rev=" + to_string(reg.rev);
    return {line};
}
