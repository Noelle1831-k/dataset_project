#include "common.h"

static const char *const REG_KEYS[] = {"vid", "dur_ms", "lang"};
static const char *const CAP_KEYS[] = {"vid", "start_ms", "dur_ms", "text"};
static const char *const REV_KEYS[] = {"vid", "start_ms", "text"};
static const char *const REM_KEYS[] = {"vid", "start_ms"};
static const char *const REP_KEYS[] = {"vid"};
static const char *const ROLL_KEYS[] = {"steps"};

static void fail(OpsResult *result, const char *code) {
    result->ok = 0;
    snprintf(result->error, sizeof(result->error), "%s", code);
}

static void okay(OpsResult *result, const char *line) {
    result->ok = 1;
    snprintf(result->line, sizeof(result->line), "%s", line);
}

static const char *validate(const ParsedLine *line, const char *const *keys, int count) {
    const char *problem = lex_only(line, keys, count);
    if (problem != NULL) return problem;
    return lex_require(line, keys, count);
}

static const char *push_entry(OpsEngine *engine, JournalKind kind, const char *vid,
                              int64_t start_ms, const char *old_text, const Cue *cue) {
    JournalEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = kind;
    snprintf(entry.vid, sizeof(entry.vid), "%s", vid);
    entry.start_ms = start_ms;
    if (old_text != NULL) snprintf(entry.old_text, sizeof(entry.old_text), "%s", old_text);
    if (cue != NULL) entry.cue = *cue;
    return jrn_record(engine->journal, &entry);
}

void ops_init(OpsEngine *engine, Registry *registry, Journal *journal) {
    engine->registry = registry;
    engine->journal = journal;
}

void ops_register(OpsEngine *engine, const ParsedLine *line, OpsResult *result) {
    memset(result, 0, sizeof(*result));
    const char *problem = validate(line, REG_KEYS, 3);
    if (problem != NULL) {
        fail(result, problem);
        return;
    }
    const char *vid = lex_pair(line, "vid");
    const char *lang = lex_pair(line, "lang");
    if (!lex_valid_tag(vid, 24) || !lex_valid_tag(lang, 12)) {
        fail(result, "ARG");
        return;
    }
    int64_t dur_ms = 0;
    char error[8];
    if (!lex_parse_int(lex_pair(line, "dur_ms"), 1, 3600000, &dur_ms, error)) {
        fail(result, error);
        return;
    }
    const char *add = reg_add(engine->registry, vid, dur_ms, lang);
    if (add != NULL) {
        fail(result, add);
        return;
    }
    problem = push_entry(engine, JRN_REG, vid, 0, NULL, NULL);
    if (problem != NULL) {
        fail(result, problem);
        return;
    }
    char line_text[128];
    snprintf(line_text, sizeof(line_text), "OK REGISTER %s", vid);
    okay(result, line_text);
}

void ops_caption(OpsEngine *engine, const ParsedLine *line, OpsResult *result) {
    memset(result, 0, sizeof(*result));
    const char *problem = validate(line, CAP_KEYS, 4);
    if (problem != NULL) {
        fail(result, problem);
        return;
    }
    Video *video = reg_get(engine->registry, lex_pair(line, "vid"));
    if (video == NULL) {
        fail(result, "NOT_FOUND");
        return;
    }
    int64_t start_ms = 0;
    int64_t dur_ms = 0;
    char error[8];
    if (!lex_parse_int(lex_pair(line, "start_ms"), 0, 3600000, &start_ms, error)) {
        fail(result, error);
        return;
    }
    if (!lex_parse_int(lex_pair(line, "dur_ms"), 1, 3600000, &dur_ms, error)) {
        fail(result, error);
        return;
    }
    if (!lex_valid_tag(lex_pair(line, "text"), 40)) {
        fail(result, "ARG");
        return;
    }
    Cue cue = dom_make_cue(start_ms, dur_ms, lex_pair(line, "text"));
    if (!dom_fits(video, &cue)) {
        fail(result, "RANGE");
        return;
    }
    problem = dom_install_cue(video, &cue);
    if (problem != NULL) {
        fail(result, problem);
        return;
    }
    problem = push_entry(engine, JRN_CAP, video->vid, 0, NULL, &cue);
    if (problem != NULL) {
        fail(result, problem);
        return;
    }
    char line_text[160];
    snprintf(line_text, sizeof(line_text), "OK CAPTION %s %" PRId64 " %" PRId64,
             video->vid, start_ms, start_ms + dur_ms);
    okay(result, line_text);
}

void ops_revise(OpsEngine *engine, const ParsedLine *line, OpsResult *result) {
    memset(result, 0, sizeof(*result));
    const char *problem = validate(line, REV_KEYS, 3);
    if (problem != NULL) {
        fail(result, problem);
        return;
    }
    Video *video = reg_get(engine->registry, lex_pair(line, "vid"));
    if (video == NULL) {
        fail(result, "NOT_FOUND");
        return;
    }
    int64_t start_ms = 0;
    char error[8];
    if (!lex_parse_int(lex_pair(line, "start_ms"), 0, 3600000, &start_ms, error)) {
        fail(result, error);
        return;
    }
    if (!lex_valid_tag(lex_pair(line, "text"), 40)) {
        fail(result, "ARG");
        return;
    }
    Cue *cue = dom_cue_at(video, start_ms);
    if (cue == NULL) {
        fail(result, "NOT_FOUND");
        return;
    }
    char old_text[48];
    snprintf(old_text, sizeof(old_text), "%s", cue->text);
    snprintf(cue->text, sizeof(cue->text), "%s", lex_pair(line, "text"));
    problem = push_entry(engine, JRN_REV, video->vid, start_ms, old_text, NULL);
    if (problem != NULL) {
        fail(result, problem);
        return;
    }
    char line_text[128];
    snprintf(line_text, sizeof(line_text), "OK REVISE %s %" PRId64, video->vid, start_ms);
    okay(result, line_text);
}

void ops_remove(OpsEngine *engine, const ParsedLine *line, OpsResult *result) {
    memset(result, 0, sizeof(*result));
    const char *problem = validate(line, REM_KEYS, 2);
    if (problem != NULL) {
        fail(result, problem);
        return;
    }
    Video *video = reg_get(engine->registry, lex_pair(line, "vid"));
    if (video == NULL) {
        fail(result, "NOT_FOUND");
        return;
    }
    int64_t start_ms = 0;
    char error[8];
    if (!lex_parse_int(lex_pair(line, "start_ms"), 0, 3600000, &start_ms, error)) {
        fail(result, error);
        return;
    }
    Cue removed;
    if (!dom_remove_cue(video, start_ms, &removed)) {
        fail(result, "NOT_FOUND");
        return;
    }
    problem = push_entry(engine, JRN_REM, video->vid, 0, NULL, &removed);
    if (problem != NULL) {
        fail(result, problem);
        return;
    }
    char line_text[128];
    snprintf(line_text, sizeof(line_text), "OK REMOVE %s %" PRId64, video->vid, start_ms);
    okay(result, line_text);
}

static const char *inverse(void *ctx, const JournalEntry *entry) {
    OpsEngine *engine = (OpsEngine *)ctx;
    if (entry->kind == JRN_REG) {
        reg_remove(engine->registry, entry->vid);
        return NULL;
    }
    Video *video = reg_get(engine->registry, entry->vid);
    if (video == NULL) return "STATE";
    if (entry->kind == JRN_CAP) {
        Cue removed;
        if (!dom_remove_cue(video, entry->cue.start_ms, &removed)) return "STATE";
    } else if (entry->kind == JRN_REV) {
        Cue *cue = dom_cue_at(video, entry->start_ms);
        if (cue == NULL) return "STATE";
        snprintf(cue->text, sizeof(cue->text), "%s", entry->old_text);
    } else if (entry->kind == JRN_REM) {
        if (dom_install_cue(video, &entry->cue) != NULL) return "STATE";
    }
    return NULL;
}

void ops_rollback(OpsEngine *engine, const ParsedLine *line, OpsResult *result) {
    memset(result, 0, sizeof(*result));
    const char *problem = validate(line, ROLL_KEYS, 1);
    if (problem != NULL) {
        fail(result, problem);
        return;
    }
    int64_t steps = 0;
    char error[8];
    if (!lex_parse_int(lex_pair(line, "steps"), 0, 1000000, &steps, error)) {
        fail(result, error);
        return;
    }
    int64_t applied = 0;
    if (!jrn_rollback(engine->journal, steps, inverse, engine, &applied, error)) {
        fail(result, error);
        return;
    }
    char line_text[64];
    snprintf(line_text, sizeof(line_text), "OK ROLLBACK %" PRId64, applied);
    okay(result, line_text);
}

void ops_report(OpsEngine *engine, const ParsedLine *line, OpsResult *result) {
    memset(result, 0, sizeof(*result));
    const char *problem = validate(line, REP_KEYS, 1);
    if (problem != NULL) {
        fail(result, problem);
        return;
    }
    const Video *video = reg_get(engine->registry, lex_pair(line, "vid"));
    if (video == NULL) {
        fail(result, "NOT_FOUND");
        return;
    }
    result->ok = 1;
    result->data = video;
}
