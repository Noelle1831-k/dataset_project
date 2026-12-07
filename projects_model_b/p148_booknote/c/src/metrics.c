#include "common.h"

static const char *REPORT_KEYS[] = {"book", "mode", "limit"};

BookStats met_book_stats(const Book *book, const Note *const *notes, int note_count) {
    BookStats stats;
    memset(&stats, 0, sizeof(stats));
    int64_t weights = 0;
    for (int i = 0; i < note_count; i++) {
        const Note *note = notes[i];
        int64_t chars = dom_chars(note);
        stats.chars += chars;
        stats.weighted += note->weight * chars;
        weights += note->weight;
        if (strcmp(note->kind, "highlight") == 0) stats.highlights++;
        if (note->chapter > stats.max_chapter) stats.max_chapter = note->chapter;
    }
    stats.notes = note_count;
    if (stats.notes != 0) {
        stats.avg_chars = stats.chars / stats.notes;
        stats.avg_weight_bp = weights * 10000 / stats.notes;
    }
    stats.score = stats.weighted * 10000 / book->pages;
    return stats;
}

int met_rank(const Registry *registry, int64_t limit, RankRow *rows, int capacity) {
    int count = 0;
    const Note *notes[MAX_NOTES];
    for (int i = 0; i < registry->book_count && count < capacity; i++) {
        int note_count = reg_notes_for(registry, registry->books[i].id, notes, MAX_NOTES);
        BookStats stats = met_book_stats(&registry->books[i], notes, note_count);
        RankRow row;
        memset(&row, 0, sizeof(row));
        row.score = stats.score;
        snprintf(row.id, ID_CAP, "%s", registry->books[i].id);
        row.notes = stats.notes;
        row.chars = stats.chars;
        rows[count++] = row;
    }
    for (int i = 1; i < count; i++) {
        RankRow key = rows[i];
        int j = i - 1;
        while (j >= 0 && (rows[j].score < key.score ||
               (rows[j].score == key.score && strcmp(rows[j].id, key.id) > 0))) {
            rows[j + 1] = rows[j];
            j--;
        }
        rows[j + 1] = key;
    }
    if (count > (int)limit) count = (int)limit;
    return count;
}

StatusCode met_report(const Registry *registry, const ParsedLine *line, Lines *out) {
    StatusCode status = lex_reject(line, REPORT_KEYS, 3);
    if (status != ST_OK) return status;
    char mode[16];
    status = lex_word(line, "mode", "summary", 15, mode);
    if (status != ST_OK) return status;
    if (strcmp(mode, "summary") != 0 && strcmp(mode, "leaderboard") != 0) return ST_ARG;
    const char *limit_text = lex_get(line, "limit");
    if (limit_text == NULL) limit_text = "3";
    int64_t limit = 0;
    status = lex_int(limit_text, &limit);
    if (status != ST_OK) return status;
    status = lex_within(limit, 1, 50);
    if (status != ST_OK) return status;
    char text[OUT_LINE_CAP];
    if (strcmp(mode, "leaderboard") == 0) {
        if (lex_has(line, "book")) return ST_ARG;
        RankRow rows[MAX_BOOKS];
        int count = met_rank(registry, limit, rows, MAX_BOOKS);
        snprintf(text, sizeof(text), "LEADERBOARD count=%d", count);
        out_add(out, text);
        for (int i = 0; i < count; i++) {
            snprintf(text, sizeof(text),
                     "RANK rank=%d id=%s score=%" PRId64 " notes=%" PRId64 " chars=%" PRId64,
                     i + 1, rows[i].id, rows[i].score, rows[i].notes, rows[i].chars);
            out_add(out, text);
        }
        return ST_OK;
    }
    if (lex_has(line, "book")) {
        char book_id[ID_CAP];
        status = lex_id(lex_get(line, "book"), 'B', book_id);
        if (status != ST_OK) return status;
        Book *book = reg_find_book((Registry *)registry, book_id);
        if (book == NULL) return ST_NOT_FOUND;
        const Note *notes[MAX_NOTES];
        int note_count = reg_notes_for(registry, book_id, notes, MAX_NOTES);
        BookStats stats = met_book_stats(book, notes, note_count);
        snprintf(text, sizeof(text),
                 "REPORT book=%s pages=%" PRId64 " notes=%" PRId64 " chars=%" PRId64
                 " highlights=%" PRId64 " avg_chars=%" PRId64 " weighted_chars=%" PRId64
                 " avg_weight_bp=%" PRId64 " score=%" PRId64 " max_chapter=%" PRId64,
                 book_id, book->pages, stats.notes, stats.chars, stats.highlights,
                 stats.avg_chars, stats.weighted, stats.avg_weight_bp, stats.score, stats.max_chapter);
        out_add(out, text);
        return ST_OK;
    }
    int64_t notes = 0;
    int64_t chars = 0;
    int64_t highlights = 0;
    int64_t weighted = 0;
    const Note *note_list[MAX_NOTES];
    for (int i = 0; i < registry->book_count; i++) {
        int note_count = reg_notes_for(registry, registry->books[i].id, note_list, MAX_NOTES);
        BookStats stats = met_book_stats(&registry->books[i], note_list, note_count);
        notes += stats.notes;
        chars += stats.chars;
        highlights += stats.highlights;
        weighted += stats.weighted;
    }
    int64_t avg_chars = notes == 0 ? 0 : chars / notes;
    RankRow top_rows[MAX_BOOKS];
    int top_count = met_rank(registry, 1, top_rows, MAX_BOOKS);
    const char *top_id = top_count == 0 ? "NONE" : top_rows[0].id;
    int64_t top_score = top_count == 0 ? 0 : top_rows[0].score;
    snprintf(text, sizeof(text),
             "REPORT books=%d notes=%" PRId64 " chars=%" PRId64 " highlights=%" PRId64
             " avg_chars=%" PRId64 " weighted_chars=%" PRId64 " top_book=%s top_score=%" PRId64,
             registry->book_count, notes, chars, highlights, avg_chars, weighted, top_id, top_score);
    out_add(out, text);
    return ST_OK;
}
