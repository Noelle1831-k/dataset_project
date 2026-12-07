#include "common.h"

static void write_line(char *out, size_t cap, const char *line)
{
    snprintf(out, cap, "%s", line);
}

StatusCode ops_add(Ops *ops, const LexLine *line, char *out, size_t cap)
{
    int64_t id = 0;
    int64_t priority_value = 0;
    if (!lex_decode_int(line->token[1], &id) ||
        !lex_decode_int(line->token[5], &priority_value)) {
        write_line(out, cap, "ERR BAD_ARG");
        return ST_BAD_ARG;
    }
    if (priority_value < 0 || priority_value > 100) {
        write_line(out, cap, "ERR BAD_ARG");
        return ST_BAD_ARG;
    }
    int priority = (int)priority_value;
    if (!dom_fields_ok(line->token[2], line->token[3], line->token[4],
                       priority)) {
        write_line(out, cap, "ERR BAD_ARG");
        return ST_BAD_ARG;
    }
    Note note;
    StatusCode status = dom_make_note(id, line->token[2], line->token[3],
                                      line->token[4], priority, &note);
    if (status != ST_OK) {
        write_line(out, cap, "ERR RANGE");
        return status;
    }
    if (reg_was_used(ops->registry, id)) {
        write_line(out, cap, "ERR EXISTS");
        return ST_EXISTS;
    }
    reg_add(ops->registry, &note);
    jrn_record(ops->journal, JK_ADD, &note);
    snprintf(out, cap,
             "OK id=%" PRId64 " notebook=%s title=%s priority=%d rev=1",
             note.id, note.notebook, note.title, note.priority);
    return ST_OK;
}

StatusCode ops_edit(Ops *ops, const LexLine *line, char *out, size_t cap)
{
    int64_t id = 0;
    int64_t priority_value = 0;
    if (!lex_decode_int(line->token[1], &id) ||
        !lex_decode_int(line->token[4], &priority_value)) {
        write_line(out, cap, "ERR BAD_ARG");
        return ST_BAD_ARG;
    }
    if (priority_value < 0 || priority_value > 100) {
        write_line(out, cap, "ERR BAD_ARG");
        return ST_BAD_ARG;
    }
    int priority = (int)priority_value;
    if (!dom_fields_ok("placeholder", line->token[2], line->token[3],
                       priority)) {
        write_line(out, cap, "ERR BAD_ARG");
        return ST_BAD_ARG;
    }
    const Note *old = reg_get(ops->registry, id);
    if (old == NULL) {
        write_line(out, cap, "ERR NOT_FOUND");
        return ST_NOT_FOUND;
    }
    Note updated;
    StatusCode status = dom_edited_note(old, line->token[2], line->token[3],
                                       priority, &updated);
    if (status != ST_OK) {
        write_line(out, cap, "ERR RANGE");
        return status;
    }
    jrn_record(ops->journal, JK_EDIT, old);
    reg_replace(ops->registry, &updated);
    snprintf(out, cap, "OK id=%" PRId64 " priority=%d rev=%d",
             updated.id, updated.priority, updated.rev);
    return ST_OK;
}

StatusCode ops_delete(Ops *ops, const LexLine *line, char *out, size_t cap)
{
    int64_t id = 0;
    if (!lex_decode_int(line->token[1], &id)) {
        write_line(out, cap, "ERR BAD_ARG");
        return ST_BAD_ARG;
    }
    const Note *old = reg_get(ops->registry, id);
    if (old == NULL) {
        write_line(out, cap, "ERR NOT_FOUND");
        return ST_NOT_FOUND;
    }
    Note removed;
    if (!reg_remove(ops->registry, id, &removed)) {
        write_line(out, cap, "ERR NOT_FOUND");
        return ST_NOT_FOUND;
    }
    jrn_record(ops->journal, JK_DELETE, &removed);
    snprintf(out, cap, "OK id=%" PRId64 " deleted=1", id);
    return ST_OK;
}

StatusCode ops_undo(Ops *ops, const LexLine *line, char *out, size_t cap)
{
    int64_t steps_value = 0;
    if (!lex_decode_int(line->token[1], &steps_value)) {
        write_line(out, cap, "ERR BAD_ARG");
        return ST_BAD_ARG;
    }
    if (steps_value < 1 || steps_value > 1000) {
        write_line(out, cap, "ERR RANGE");
        return ST_RANGE;
    }
    int steps = (int)steps_value;
    if (!jrn_can_replay(ops->journal, steps)) {
        write_line(out, cap, "ERR EMPTY");
        return ST_EMPTY;
    }
    for (int count = 0; count < steps; ++count) {
        JournalEntry entry;
        if (!jrn_pop(ops->journal, &entry)) {
            break;
        }
        Note removed;
        if (entry.kind == JK_ADD) {
            reg_remove(ops->registry, entry.note.id, &removed);
        } else if (entry.kind == JK_EDIT) {
            reg_replace(ops->registry, &entry.note);
        } else {
            reg_restore(ops->registry, &entry.note);
        }
    }
    snprintf(out, cap, "OK undone=%d size=%zu", steps,
             reg_size(ops->registry));
    return ST_OK;
}
