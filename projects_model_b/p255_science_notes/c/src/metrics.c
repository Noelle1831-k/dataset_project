#include "common.h"

typedef struct { char subject[LABEL_SIZE]; int64_t words; } SubjectTotal;

static int compare_numbers(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left, b = *(const int64_t *)right;
    return (a > b) - (a < b);
}

void met_print_note(const Note *note) {
    char tags[64];
    dom_format_tags(note, tags, sizeof(tags));
    printf("NOTE nid=%s book=%s kind=%s words=%lld tags=%s bookmark=%d highlight=%d score=%lld\n",
           note->nid, note->book, note->kind, (long long)note->words, tags,
           note->bookmark, note->highlight, (long long)dom_score(note));
}

void met_print_rank(int rank, const Note *note) {
    printf("RANK rank=%d nid=%s book=%s score=%lld words=%lld\n", rank, note->nid, note->book,
           (long long)dom_score(note), (long long)note->words);
}

static void add_subject(SubjectTotal *subjects, int *count, const char *name, int64_t words) {
    for (int i = 0; i < *count; ++i) if (strcmp(subjects[i].subject, name) == 0) { subjects[i].words += words; return; }
    if (*count < MAX_BOOKS) {
        snprintf(subjects[*count].subject, LABEL_SIZE, "%s", name);
        subjects[*count].words = words;
        (*count)++;
    }
}

StatusCode met_stats(Registry *reg, const Parsed *args) {
    static const char *const KEYS[] = {"mode", "book"};
    StatusCode status = lex_allow(args, KEYS, 2);
    if (status != ST_OK) return status;
    const char *raw = lex_get(args, "book");
    const char *book = "*";
    int book_count = reg->book_count;
    if (raw != NULL && strcmp(raw, "*") != 0) {
        if (!dom_is_word(raw, 24)) return ST_BAD_ARG;
        if (reg_find_book(reg, raw) == NULL) return ST_NOT_FOUND;
        book = raw;
        book_count = 1;
    }
    NoteList list;
    srch_scan(reg, book, "*", "*", 0, MAX_WORDS, &list);
    int64_t values[MAX_NOTES];
    int64_t total = 0, mean = 0, median = 0, p90 = 0;
    for (int i = 0; i < list.count; ++i) { values[i] = list.rows[i]->words; total += values[i]; }
    if (list.count > 0) {
        qsort(values, (size_t)list.count, sizeof(int64_t), compare_numbers);
        mean = total / list.count;
        median = values[(list.count - 1) / 2];
        int rank = (9 * list.count + 9) / 10;
        p90 = values[rank - 1];
    }
    SubjectTotal subjects[MAX_BOOKS];
    int subject_count = 0;
    for (int i = 0; i < list.count; ++i) {
        Book *entry = reg_find_book(reg, list.rows[i]->book);
        add_subject(subjects, &subject_count, entry == NULL ? "-" : entry->subject, list.rows[i]->words);
    }
    const char *top_subject = "-";
    int64_t best_words = -1;
    for (int i = 0; i < subject_count; ++i) {
        if (subjects[i].words > best_words ||
            (subjects[i].words == best_words && strcmp(subjects[i].subject, top_subject) < 0)) {
            best_words = subjects[i].words;
            top_subject = subjects[i].subject;
        }
    }
    const char *top_nid = "-";
    int64_t best_score = -1;
    for (int i = 0; i < list.count; ++i) {
        int64_t score = dom_score(list.rows[i]);
        if (score > best_score || (score == best_score && strcmp(list.rows[i]->nid, top_nid) < 0)) {
            best_score = score;
            top_nid = list.rows[i]->nid;
        }
    }
    printf("STATS notes=%d books=%d words_total=%lld mean=%lld median=%lld p90=%lld top_subject=%s top_nid=%s\n",
           list.count, book_count, (long long)total, (long long)mean, (long long)median,
           (long long)p90, top_subject, top_nid);
    return ST_OK;
}
