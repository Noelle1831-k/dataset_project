#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
struct Stats {
    size_t count = 0;
    i64 total = 0, mean = 0, median = 0, p90 = 0;
    string top_subject = "-", top_nid = "-";
};

Stats evaluate(const Registry& repo, const vector<const Note*>& notes) {
    Stats result;
    result.count = notes.size();
    vector<i64> values;
    for (const Note* item : notes) {
        values.push_back(item->words);
        result.total += item->words;
    }
    sort(values.begin(), values.end());
    if (result.count > 0) {
        result.mean = result.total / static_cast<i64>(result.count);
        result.median = values[(result.count - 1) / 2];
        const size_t rank = (9 * result.count + 9) / 10;
        result.p90 = values[rank - 1];
    }
    map<string, i64> subjects;
    for (const Note* item : notes) {
        const Book* book = repo.find_book(item->book);
        subjects[book == nullptr ? "-" : book->subject] += item->words;
    }
    i64 best_words = -1;
    for (const auto& entry : subjects) {
        if (entry.second > best_words || (entry.second == best_words && entry.first < result.top_subject)) {
            best_words = entry.second;
            result.top_subject = entry.first;
        }
    }
    i64 best_score = -1;
    for (const Note* item : notes) {
        const i64 score = note_score(*item);
        if (score > best_score || (score == best_score && item->nid < result.top_nid)) {
            best_score = score;
            result.top_nid = item->nid;
        }
    }
    return result;
}
}  // namespace

vector<string> engine::query_stats(const Registry& repo, const Args& args) {
    allow_keys(args, {"mode", "book"});
    vector<const Note*> notes;
    size_t book_count = repo.book_count();
    auto it = args.find("book");
    if (it != args.end() && it->second != "*") {
        const string book = token_arg(args, "book", nullopt);
        if (repo.find_book(book) == nullptr) throw Fault{Status::NotFound};
        for (const auto& entry : repo.notes) if (entry.second.book == book) notes.push_back(&entry.second);
        book_count = 1;
    } else {
        for (const auto& entry : repo.notes) notes.push_back(&entry.second);
    }
    Stats stats = evaluate(repo, notes);
    return {"STATS notes=" + to_string(stats.count) + " books=" + to_string(book_count) +
            " words_total=" + to_string(stats.total) + " mean=" + to_string(stats.mean) +
            " median=" + to_string(stats.median) + " p90=" + to_string(stats.p90) +
            " top_subject=" + stats.top_subject + " top_nid=" + stats.top_nid};
}
