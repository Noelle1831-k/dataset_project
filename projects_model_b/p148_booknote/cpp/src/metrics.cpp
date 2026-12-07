#include "common.hpp"

namespace engine {
namespace met {
using namespace std;

BookStats book_stats(const Book& book, const vector<Note>& notes) {
    BookStats stats;
    i64 weights = 0;
    for (const Note& note : notes) {
        i64 chars = dom_chars(note);
        stats.chars += chars;
        stats.weighted += note.weight * chars;
        weights += note.weight;
        if (note.kind == "highlight") ++stats.highlights;
        if (note.chapter > stats.max_chapter) stats.max_chapter = note.chapter;
    }
    stats.notes = static_cast<i64>(notes.size());
    if (stats.notes != 0) {
        stats.avg_chars = stats.chars / stats.notes;
        stats.avg_weight_bp = weights * 10000 / stats.notes;
    }
    stats.score = stats.weighted * 10000 / book.pages;
    return stats;
}

vector<RankRow> rank(const Registry& registry, i64 limit) {
    vector<RankRow> rows;
    for (const Book& book : registry.books) {
        BookStats stats = book_stats(book, registry.notes_for(book.id));
        rows.push_back(RankRow{stats.score, book.id, stats.notes, stats.chars});
    }
    sort(rows.begin(), rows.end(), [](const RankRow& left, const RankRow& right) {
        if (left.score != right.score) return left.score > right.score;
        return left.id < right.id;
    });
    if (static_cast<i64>(rows.size()) > limit) rows.resize(static_cast<size_t>(limit));
    return rows;
}

vector<string> report(const Registry& registry, const map<string, string>& args) {
    reject_unknown(args, {"book", "mode", "limit"});
    string mode = "summary";
    if (has_arg(args, "mode")) {
        check(lex_word(args, "mode", mode));
        mode = ascii_lower(mode);
    }
    if (mode != "summary" && mode != "leaderboard") throw Status::Arg;
    string limit_text = "3";
    if (has_arg(args, "limit")) check(lex_require(args, "limit", limit_text));
    i64 limit = 0;
    check(lex_int(limit_text, limit));
    check(lex_within(limit, 1, 50));
    if (mode == "leaderboard") {
        if (has_arg(args, "book")) throw Status::Arg;
        vector<RankRow> rows = rank(registry, limit);
        vector<string> lines{"LEADERBOARD count=" + to_string(rows.size())};
        for (size_t i = 0; i < rows.size(); ++i) {
            lines.push_back("RANK rank=" + to_string(i + 1) + " id=" + rows[i].id + " score=" +
                            to_string(rows[i].score) + " notes=" + to_string(rows[i].notes) +
                            " chars=" + to_string(rows[i].chars));
        }
        return lines;
    }
    if (has_arg(args, "book")) {
        string book_id;
        check(lex_id(args.at("book"), 'B', book_id));
        const Book* book = nullptr;
        for (const Book& current : registry.books) {
            if (current.id == book_id) book = &current;
        }
        if (book == nullptr) throw Status::NotFound;
        BookStats stats = book_stats(*book, registry.notes_for(book_id));
        return {"REPORT book=" + book_id + " pages=" + to_string(book->pages) +
                " notes=" + to_string(stats.notes) + " chars=" + to_string(stats.chars) +
                " highlights=" + to_string(stats.highlights) + " avg_chars=" + to_string(stats.avg_chars) +
                " weighted_chars=" + to_string(stats.weighted) + " avg_weight_bp=" +
                to_string(stats.avg_weight_bp) + " score=" + to_string(stats.score) +
                " max_chapter=" + to_string(stats.max_chapter)};
    }
    i64 notes = 0;
    i64 chars = 0;
    i64 highlights = 0;
    i64 weighted = 0;
    for (const Book& book : registry.books) {
        BookStats stats = book_stats(book, registry.notes_for(book.id));
        notes += stats.notes;
        chars += stats.chars;
        highlights += stats.highlights;
        weighted += stats.weighted;
    }
    i64 avg_chars = notes == 0 ? 0 : chars / notes;
    vector<RankRow> top = rank(registry, 1);
    string top_id = top.empty() ? "NONE" : top[0].id;
    i64 top_score = top.empty() ? 0 : top[0].score;
    return {"REPORT books=" + to_string(registry.books.size()) + " notes=" + to_string(notes) +
            " chars=" + to_string(chars) + " highlights=" + to_string(highlights) +
            " avg_chars=" + to_string(avg_chars) + " weighted_chars=" + to_string(weighted) +
            " top_book=" + top_id + " top_score=" + to_string(top_score)};
}
}
}
