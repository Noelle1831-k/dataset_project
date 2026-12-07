#include "common.h"

static const char *const CREATE_KEYS[] = {"book", "subject", "title"};
static const char *const NOTE_KEYS[] = {"nid", "book", "kind", "words", "tags", "bookmark", "highlight"};
static const char *const UPDATE_KEYS[] = {"nid", "words", "tags", "bookmark", "highlight"};
static const char *const REMOVE_KEYS[] = {"nid"};
static const char *const ROLLBACK_KEYS[] = {"steps"};

StatusCode ops_create(Engine *engine, const Parsed *args) {
    StatusCode status = lex_allow(args, CREATE_KEYS, 3);
    if (status != ST_OK) return status;
    const char *book = NULL, *subject = NULL, *title = NULL;
    if ((status = lex_require(args, "book", &book)) != ST_OK ||
        (status = lex_require(args, "subject", &subject)) != ST_OK ||
        (status = lex_require(args, "title", &title)) != ST_OK) return status;
    Book item;
    if ((status = dom_make_book(book, subject, title, &item)) != ST_OK) return status;
    if (reg_find_book(&engine->reg, item.book) != NULL) return ST_DUPLICATE;
    jrn_record(&engine->journal, &engine->reg);
    if ((status = reg_add_book(&engine->reg, &item)) != ST_OK) return status;
    engine->rev++;
    printf("OK BOOK book=%s subject=%s title=%s rev=%lld\n", item.book, item.subject, item.title,
           (long long)engine->rev);
    return ST_OK;
}

StatusCode ops_note(Engine *engine, const Parsed *args) {
    StatusCode status = lex_allow(args, NOTE_KEYS, 7);
    if (status != ST_OK) return status;
    const char *nid = NULL, *book = NULL, *kind = NULL;
    if ((status = lex_token(args, "nid", NULL, &nid)) != ST_OK ||
        (status = lex_token(args, "book", NULL, &book)) != ST_OK) return status;
    if (reg_find_book(&engine->reg, book) == NULL) return ST_NOT_FOUND;
    if (reg_find_note(&engine->reg, nid) != NULL) return ST_DUPLICATE;
    if ((status = lex_enum(args, "kind", DOM_KINDS, 3, NULL, &kind)) != ST_OK) return status;
    int64_t words = 0, bookmark = 0, highlight = 0;
    if ((status = lex_int(args, "words", NULL, 0, MAX_WORDS, &words)) != ST_OK ||
        (status = lex_int(args, "bookmark", &(int64_t){0}, 0, 1, &bookmark)) != ST_OK ||
        (status = lex_int(args, "highlight", &(int64_t){0}, 0, 1, &highlight)) != ST_OK) return status;
    const char *raw_tags = lex_get(args, "tags");
    char tags[MAX_TAGS][TAG_SIZE];
    int tag_count = 0;
    if ((status = dom_parse_tags(raw_tags == NULL ? "-" : raw_tags, tags, &tag_count)) != ST_OK) return status;
    Note item;
    if ((status = dom_make_note(nid, book, kind, words, tags, tag_count,
                                (int)bookmark, (int)highlight, &item)) != ST_OK) return status;
    jrn_record(&engine->journal, &engine->reg);
    if ((status = reg_add_note(&engine->reg, &item)) != ST_OK) return status;
    engine->rev++;
    printf("OK NOTE nid=%s book=%s kind=%s words=%lld rev=%lld\n", item.nid, item.book, item.kind,
           (long long)item.words, (long long)engine->rev);
    return ST_OK;
}

StatusCode ops_update(Engine *engine, const Parsed *args) {
    StatusCode status = lex_allow(args, UPDATE_KEYS, 5);
    if (status != ST_OK) return status;
    const char *nid = NULL;
    if ((status = lex_token(args, "nid", NULL, &nid)) != ST_OK) return status;
    Note *old = reg_find_note(&engine->reg, nid);
    if (old == NULL) return ST_NOT_FOUND;
    if (!lex_has(args, "words") && !lex_has(args, "tags") &&
        !lex_has(args, "bookmark") && !lex_has(args, "highlight")) return ST_BAD_ARG;
    int64_t words = 0, bookmark = 0, highlight = 0;
    if ((status = lex_int(args, "words", &old->words, 0, MAX_WORDS, &words)) != ST_OK ||
        (status = lex_int(args, "bookmark", &(int64_t){old->bookmark}, 0, 1, &bookmark)) != ST_OK ||
        (status = lex_int(args, "highlight", &(int64_t){old->highlight}, 0, 1, &highlight)) != ST_OK) return status;
    char tags[MAX_TAGS][TAG_SIZE];
    int tag_count = old->tag_count;
    for (int i = 0; i < tag_count; ++i) snprintf(tags[i], TAG_SIZE, "%s", old->tags[i]);
    if (lex_has(args, "tags") && (status = dom_parse_tags(lex_get(args, "tags"), tags, &tag_count)) != ST_OK) return status;
    Note item;
    if ((status = dom_make_note(nid, old->book, old->kind, words, tags, tag_count,
                                (int)bookmark, (int)highlight, &item)) != ST_OK) return status;
    jrn_record(&engine->journal, &engine->reg);
    if ((status = reg_add_note(&engine->reg, &item)) != ST_OK) return status;
    engine->rev++;
    printf("OK UPDATE nid=%s words=%lld bookmark=%d highlight=%d rev=%lld\n", item.nid,
           (long long)item.words, item.bookmark, item.highlight, (long long)engine->rev);
    return ST_OK;
}

StatusCode ops_remove(Engine *engine, const Parsed *args) {
    StatusCode status = lex_allow(args, REMOVE_KEYS, 1);
    if (status != ST_OK) return status;
    const char *nid = NULL;
    if ((status = lex_token(args, "nid", NULL, &nid)) != ST_OK) return status;
    if (reg_find_note(&engine->reg, nid) == NULL) return ST_NOT_FOUND;
    jrn_record(&engine->journal, &engine->reg);
    reg_remove_note(&engine->reg, nid);
    engine->rev++;
    printf("OK REMOVE nid=%s rev=%lld\n", nid, (long long)engine->rev);
    return ST_OK;
}

StatusCode ops_rollback(Engine *engine, const Parsed *args) {
    StatusCode status = lex_allow(args, ROLLBACK_KEYS, 1);
    if (status != ST_OK) return status;
    int64_t steps = 0;
    if ((status = lex_int(args, "steps", NULL, 0, 100000, &steps)) != ST_OK) return status;
    int reverted = jrn_rollback(&engine->journal, &engine->reg, (int)steps);
    engine->rev++;
    printf("OK ROLLBACK reverted=%d rev=%lld\n", reverted, (long long)engine->rev);
    return ST_OK;
}
