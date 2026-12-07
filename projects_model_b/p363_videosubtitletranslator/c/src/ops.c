#include "common.h"

static const char *const CREATE_KEYS[] = {
    "id", "video", "src", "dst", "fmt", "cues", "chars"
};
static const char *const TRANSLATE_KEYS[] = {"id", "segs"};
static const char *const REVISE_KEYS[] = {"id", "cues", "chars", "fmt"};
static const char *const LOCK_KEYS[] = {"id"};
static const char *const ROLLBACK_KEYS[] = {"n"};

StatusCode ops_create(OperationEngine *eng, const Line *line, TextBuf *out)
{
    StatusCode st;
    char pid[PID_LEN];
    char video[NAME_LEN];
    char src[8];
    char dst[8];
    char fmt[8];
    int64_t cues;
    int64_t chars;
    Project project;
    st = lex_has_only(line, CREATE_KEYS, 7);
    if (st != ST_OK) return st;
    st = lex_require(line, CREATE_KEYS, 7);
    if (st != ST_OK) return st;
    st = lex_parse_word(lex_field(line, "id"), 1, 24, pid, sizeof(pid));
    if (st != ST_OK) return st;
    st = lex_parse_word(lex_field(line, "video"), 1, 32, video, sizeof(video));
    if (st != ST_OK) return st;
    st = lex_parse_enum(lex_field(line, "src"), LANG_NAMES, 10, src, sizeof(src));
    if (st != ST_OK) return st;
    st = lex_parse_enum(lex_field(line, "dst"), LANG_NAMES, 10, dst, sizeof(dst));
    if (st != ST_OK) return st;
    st = lex_parse_enum(lex_field(line, "fmt"), FORMAT_NAMES, 2, fmt, sizeof(fmt));
    if (st != ST_OK) return st;
    if (strcmp(src, dst) == 0) return ST_ARG;
    st = lex_parse_int(lex_field(line, "cues"), 1, MAX_CUES, &cues);
    if (st != ST_OK) return st;
    st = lex_parse_int(lex_field(line, "chars"), 0, MAX_CHARS, &chars);
    if (st != ST_OK) return st;
    dom_build(&project, pid, video, src, dst, fmt, cues, chars);
    if (!reg_add(eng->reg, &project)) return ST_DUP;
    st = jrn_record_create(eng->jrn, pid);
    if (st != ST_OK) return st;
    return tb_printf(out, "OK id=%s cost=%" PRId64 " status=open",
                     pid, project.cost) ? ST_OK : ST_EMPTY;
}

StatusCode ops_translate(OperationEngine *eng, const Line *line, TextBuf *out)
{
    StatusCode st;
    char pid[PID_LEN];
    int64_t segs;
    Snapshot snap;
    Project *project;
    st = lex_has_only(line, TRANSLATE_KEYS, 2);
    if (st != ST_OK) return st;
    st = lex_require(line, TRANSLATE_KEYS, 2);
    if (st != ST_OK) return st;
    st = lex_parse_word(lex_field(line, "id"), 1, 24, pid, sizeof(pid));
    if (st != ST_OK) return st;
    project = reg_get(eng->reg, pid);
    if (!project) return ST_NOT_FOUND;
    if (strcmp(project->status, "locked") == 0) return ST_STATE;
    st = lex_parse_int(lex_field(line, "segs"), 0, project->cues, &segs);
    if (st != ST_OK) return st;
    dom_snapshot(project, &snap);
    project->segs = segs;
    project->coverage = dom_coverage_bps(segs, project->cues);
    dom_classify(segs, project->cues, project->status, sizeof(project->status));
    st = jrn_record_mutation(eng->jrn, pid, &snap);
    if (st != ST_OK) return st;
    return tb_printf(out,
                     "OK id=%s status=%s coverage=%" PRId64 " segs=%" PRId64 "%s",
                     pid, project->status, project->coverage, segs,
                     project->coverage < LOW_COVERAGE ? " alert=LOW" : "")
        ? ST_OK : ST_EMPTY;
}

StatusCode ops_revise(OperationEngine *eng, const Line *line, TextBuf *out)
{
    StatusCode st;
    char pid[PID_LEN];
    char fmt[8];
    int64_t cues;
    int64_t chars;
    Snapshot snap;
    Project *project;
    st = lex_has_only(line, REVISE_KEYS, 4);
    if (st != ST_OK) return st;
    st = lex_require(line, REVISE_KEYS, 3);
    if (st != ST_OK) return st;
    st = lex_parse_word(lex_field(line, "id"), 1, 24, pid, sizeof(pid));
    if (st != ST_OK) return st;
    project = reg_get(eng->reg, pid);
    if (!project) return ST_NOT_FOUND;
    if (strcmp(project->status, "locked") == 0) return ST_STATE;
    st = lex_parse_int(lex_field(line, "cues"), 1, MAX_CUES, &cues);
    if (st != ST_OK) return st;
    st = lex_parse_int(lex_field(line, "chars"), 0, MAX_CHARS, &chars);
    if (st != ST_OK) return st;
    if (lex_field(line, "fmt") != NULL) {
        st = lex_parse_enum(lex_field(line, "fmt"), FORMAT_NAMES, 2, fmt, sizeof(fmt));
        if (st != ST_OK) return st;
    } else {
        snprintf(fmt, sizeof(fmt), "%s", project->fmt);
    }
    if (cues > MAX_CUES || chars > MAX_CHARS) return ST_RANGE;
    dom_snapshot(project, &snap);
    project->cues = cues;
    project->chars = chars;
    snprintf(project->fmt, sizeof(project->fmt), "%s", fmt);
    project->segs = 0;
    project->coverage = 0;
    snprintf(project->status, sizeof(project->status), "open");
    project->rev += 1;
    dom_refresh_cost(project);
    st = jrn_record_mutation(eng->jrn, pid, &snap);
    if (st != ST_OK) return st;
    return tb_printf(out, "OK id=%s cost=%" PRId64 " rev=%" PRId64 " status=%s",
                     pid, project->cost, project->rev, project->status)
        ? ST_OK : ST_EMPTY;
}

StatusCode ops_lock(OperationEngine *eng, const Line *line, TextBuf *out)
{
    StatusCode st;
    char pid[PID_LEN];
    Snapshot snap;
    Project *project;
    st = lex_has_only(line, LOCK_KEYS, 1);
    if (st != ST_OK) return st;
    st = lex_require(line, LOCK_KEYS, 1);
    if (st != ST_OK) return st;
    st = lex_parse_word(lex_field(line, "id"), 1, 24, pid, sizeof(pid));
    if (st != ST_OK) return st;
    project = reg_get(eng->reg, pid);
    if (!project) return ST_NOT_FOUND;
    if (strcmp(project->status, "locked") != 0) {
        dom_snapshot(project, &snap);
        snprintf(project->status, sizeof(project->status), "locked");
        st = jrn_record_mutation(eng->jrn, pid, &snap);
        if (st != ST_OK) return st;
    }
    return tb_printf(out, "OK id=%s status=%s", pid, project->status)
        ? ST_OK : ST_EMPTY;
}

StatusCode ops_rollback(OperationEngine *eng, const Line *line, TextBuf *out)
{
    StatusCode st;
    int64_t n;
    st = lex_has_only(line, ROLLBACK_KEYS, 1);
    if (st != ST_OK) return st;
    st = lex_require(line, ROLLBACK_KEYS, 1);
    if (st != ST_OK) return st;
    st = lex_parse_int(lex_field(line, "n"), 1, 1000, &n);
    if (st != ST_OK) return st;
    if (n > jrn_size(eng->jrn)) return ST_RANGE;
    st = jrn_undo(eng->jrn, eng->reg, n);
    if (st != ST_OK) return st;
    return tb_printf(out, "OK rolled=%" PRId64 " size=%" PRId64,
                     n, jrn_size(eng->jrn)) ? ST_OK : ST_EMPTY;
}
