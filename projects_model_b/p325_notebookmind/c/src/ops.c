#include "common.h"

static const char *const HELP_SYNTAX = "SYNTAX";
static const char *const HELP_ARG = "ARG";

static int ops_decode(const Field *fields, int nfields, const char *const *required,
                      int req_count, const char *const *optional, int opt_count,
                      FieldMap *data, const char **error) {
    const char *allowed[MAX_FIELDS];
    int allowed_count = 0;
    for (int i = 0; i < req_count; i += 1) {
        allowed[allowed_count++] = required[i];
    }
    for (int i = 0; i < opt_count; i += 1) {
        allowed[allowed_count++] = optional[i];
    }
    if (!lex_gather(fields, nfields, allowed, allowed_count, data)) {
        *error = HELP_SYNTAX;
        return 0;
    }
    for (int i = 0; i < req_count; i += 1) {
        if (!lex_has(data, required[i])) {
            *error = HELP_ARG;
            return 0;
        }
    }
    return 1;
}

static int64_t ops_page_total(const Registry *reg, const char *page_id) {
    Idea rows[PAGE_IDEA_CAP];
    int count = reg_page_ideas(reg, page_id, rows, PAGE_IDEA_CAP);
    int64_t total = 0;
    for (int i = 0; i < count; i += 1) {
        total += rows[i].weight;
    }
    return total;
}

static void ops_alert(Output *out, const char *page_id, int64_t before, int64_t after) {
    if (before < ALERT_THRESHOLD && ALERT_THRESHOLD <= after) {
        out_push(out, "ALERT page=%s total=%" PRId64, page_id, after);
    }
}

void ops_handle(Engine *engine, const char *verb, const Field *fields, int nfields,
                Output *out) {
    if (strcmp(verb, "NOTEBOOK") == 0) {
        ops_cmd_notebook(engine, fields, nfields, out);
    } else if (strcmp(verb, "PAGE") == 0) {
        ops_cmd_page(engine, fields, nfields, out);
    } else if (strcmp(verb, "IDEA") == 0) {
        ops_cmd_idea(engine, fields, nfields, out);
    } else if (strcmp(verb, "UPDATE") == 0) {
        ops_cmd_update(engine, fields, nfields, out);
    } else if (strcmp(verb, "REMOVE") == 0) {
        ops_cmd_remove(engine, fields, nfields, out);
    } else if (strcmp(verb, "ROLLBACK") == 0) {
        ops_cmd_rollback(engine, fields, nfields, out);
    } else {
        out_error(out, "SYNTAX", NULL);
    }
}

void ops_cmd_notebook(Engine *engine, const Field *fields, int nfields, Output *out) {
    const char *required[] = {"id", "title", "color"};
    FieldMap data;
    const char *error = NULL;
    if (!ops_decode(fields, nfields, required, 3, NULL, 0, &data, &error)) {
        out_error(out, error, NULL);
        return;
    }
    const char *id = lex_get(&data, "id");
    const char *title = lex_get(&data, "title");
    const char *color = lex_get(&data, "color");
    if (!lex_valid_id(id) || !lex_valid_label(title)) {
        out_error(out, "ARG", NULL);
        return;
    }
    if (!dom_color_valid(color)) {
        out_push(out, "ERR COLOR color=%s", color);
        return;
    }
    if (reg_notebook(&engine->reg, id) != NULL) {
        out_push(out, "ERR DUP id=%s", id);
        return;
    }
    if (reg_capacity_left(&engine->reg, "notebook") < 1) {
        out_error(out, "LIMIT", NULL);
        return;
    }
    if (!jrn_record(&engine->jrn, "NOTEBOOK", &engine->reg)) {
        out_error(out, "STATE", NULL);
        return;
    }
    Notebook nb;
    dom_build_notebook(&nb, id, title, color);
    reg_add_notebook(&engine->reg, &nb);
    out_push(out, "OK NOTEBOOK id=%s color=%s", id, color);
}

void ops_cmd_page(Engine *engine, const Field *fields, int nfields, Output *out) {
    const char *required[] = {"id", "nb", "order", "title"};
    FieldMap data;
    const char *error = NULL;
    if (!ops_decode(fields, nfields, required, 4, NULL, 0, &data, &error)) {
        out_error(out, error, NULL);
        return;
    }
    const char *id = lex_get(&data, "id");
    const char *nb = lex_get(&data, "nb");
    const char *title = lex_get(&data, "title");
    int64_t order = 0;
    if (!lex_valid_id(id) || !lex_valid_label(title)) {
        out_error(out, "ARG", NULL);
        return;
    }
    if (lex_parse_i64(lex_get(&data, "order"), &order) != ST_OK ||
        !lex_in_range(order, ORDER_MIN, ORDER_MAX)) {
        out_error(out, "ARG", NULL);
        return;
    }
    if (reg_notebook(&engine->reg, nb) == NULL) {
        out_push(out, "ERR NOTFOUND id=%s", nb);
        return;
    }
    if (reg_page(&engine->reg, id) != NULL) {
        out_push(out, "ERR DUP id=%s", id);
        return;
    }
    if (reg_capacity_left(&engine->reg, "page") < 1) {
        out_error(out, "LIMIT", NULL);
        return;
    }
    if (!jrn_record(&engine->jrn, "PAGE", &engine->reg)) {
        out_error(out, "STATE", NULL);
        return;
    }
    Page page;
    dom_build_page(&page, id, nb, order, title);
    reg_add_page(&engine->reg, &page);
    out_push(out, "OK PAGE id=%s nb=%s order=%" PRId64, id, nb, order);
}

void ops_cmd_idea(Engine *engine, const Field *fields, int nfields, Output *out) {
    const char *required[] = {"id", "page", "tool", "weight", "label", "color"};
    FieldMap data;
    const char *error = NULL;
    if (!ops_decode(fields, nfields, required, 6, NULL, 0, &data, &error)) {
        out_error(out, error, NULL);
        return;
    }
    const char *id = lex_get(&data, "id");
    const char *page_id = lex_get(&data, "page");
    const char *tool = lex_get(&data, "tool");
    const char *label = lex_get(&data, "label");
    const char *color = lex_get(&data, "color");
    int64_t weight = 0;
    if (!lex_valid_id(id) || !lex_valid_label(label)) {
        out_error(out, "ARG", NULL);
        return;
    }
    if (lex_parse_i64(lex_get(&data, "weight"), &weight) != ST_OK ||
        !lex_in_range(weight, WEIGHT_MIN, WEIGHT_MAX)) {
        out_error(out, "ARG", NULL);
        return;
    }
    if (!dom_tool_valid(tool)) {
        out_push(out, "ERR TOOL tool=%s", tool);
        return;
    }
    if (!dom_color_valid(color)) {
        out_push(out, "ERR COLOR color=%s", color);
        return;
    }
    const Page *page = reg_page(&engine->reg, page_id);
    if (page == NULL) {
        out_push(out, "ERR NOTFOUND id=%s", page_id);
        return;
    }
    if (reg_idea(&engine->reg, id) != NULL) {
        out_push(out, "ERR DUP id=%s", id);
        return;
    }
    Idea existing[PAGE_IDEA_CAP];
    int page_ideas = reg_page_ideas(&engine->reg, page->id, existing, PAGE_IDEA_CAP);
    if (page_ideas >= PAGE_IDEA_CAP || reg_capacity_left(&engine->reg, "idea") < 1) {
        out_error(out, "LIMIT", NULL);
        return;
    }
    int64_t before = ops_page_total(&engine->reg, page->id);
    if (!jrn_record(&engine->jrn, "IDEA", &engine->reg)) {
        out_error(out, "STATE", NULL);
        return;
    }
    Idea idea;
    dom_build_idea(&idea, id, page->id, tool, weight, label, color);
    reg_add_idea(&engine->reg, &idea);
    out_push(out, "OK IDEA id=%s page=%s weight=%" PRId64, id, page->id, weight);
    ops_alert(out, page->id, before, before + weight);
}

void ops_cmd_update(Engine *engine, const Field *fields, int nfields, Output *out) {
    const char *required[] = {"id"};
    const char *optional[] = {"weight", "label", "color", "tool"};
    FieldMap data;
    const char *error = NULL;
    if (!ops_decode(fields, nfields, required, 1, optional, 4, &data, &error)) {
        out_error(out, error, NULL);
        return;
    }
    if (data.count == 1) {
        out_error(out, "ARG", NULL);
        return;
    }
    IdeaUpdate changes;
    memset(&changes, 0, sizeof(changes));
    if (lex_has(&data, "weight")) {
        int64_t weight = 0;
        if (lex_parse_i64(lex_get(&data, "weight"), &weight) != ST_OK ||
            !lex_in_range(weight, WEIGHT_MIN, WEIGHT_MAX)) {
            out_error(out, "ARG", NULL);
            return;
        }
        changes.has_weight = true;
        changes.weight = weight;
    }
    if (lex_has(&data, "label")) {
        const char *label = lex_get(&data, "label");
        if (!lex_valid_label(label)) {
            out_error(out, "ARG", NULL);
            return;
        }
        changes.has_label = true;
        snprintf(changes.label, sizeof(changes.label), "%s", label);
    }
    if (lex_has(&data, "color")) {
        const char *color = lex_get(&data, "color");
        if (!dom_color_valid(color)) {
            out_push(out, "ERR COLOR color=%s", color);
            return;
        }
        changes.has_color = true;
        snprintf(changes.color, sizeof(changes.color), "%s", color);
    }
    if (lex_has(&data, "tool")) {
        const char *tool = lex_get(&data, "tool");
        if (!dom_tool_valid(tool)) {
            out_push(out, "ERR TOOL tool=%s", tool);
            return;
        }
        changes.has_tool = true;
        snprintf(changes.tool, sizeof(changes.tool), "%s", tool);
    }
    const Idea *found = reg_idea(&engine->reg, lex_get(&data, "id"));
    if (found == NULL) {
        out_push(out, "ERR NOTFOUND id=%s", lex_get(&data, "id"));
        return;
    }
    Idea original = *found;
    int64_t before = ops_page_total(&engine->reg, original.page);
    if (!jrn_record(&engine->jrn, "UPDATE", &engine->reg)) {
        out_error(out, "STATE", NULL);
        return;
    }
    Idea updated;
    dom_with_updates(&original, &changes, &updated);
    reg_set_idea(&engine->reg, &updated);
    int64_t delta = updated.weight - original.weight;
    out_push(out, "OK UPDATE id=%s weight=%" PRId64 " delta=%" PRId64,
             updated.id, updated.weight, delta);
    ops_alert(out, original.page, before, before + delta);
}

void ops_cmd_remove(Engine *engine, const Field *fields, int nfields, Output *out) {
    const char *kinds[] = {"idea", "page", "notebook"};
    FieldMap data;
    if (!lex_gather(fields, nfields, kinds, 3, &data)) {
        out_error(out, "SYNTAX", NULL);
        return;
    }
    int present = 0;
    const char *kind = NULL;
    for (int i = 0; i < 3; i += 1) {
        if (lex_has(&data, kinds[i])) {
            present += 1;
            kind = kinds[i];
        }
    }
    if (present != 1) {
        out_error(out, "ARG", NULL);
        return;
    }
    const char *target = lex_get(&data, kind);
    if (!lex_valid_id(target)) {
        out_error(out, "ARG", NULL);
        return;
    }
    bool found = false;
    if (strcmp(kind, "idea") == 0) {
        found = reg_idea(&engine->reg, target) != NULL;
    } else if (strcmp(kind, "page") == 0) {
        found = reg_page(&engine->reg, target) != NULL;
    } else {
        found = reg_notebook(&engine->reg, target) != NULL;
    }
    if (!found) {
        out_push(out, "ERR NOTFOUND id=%s", target);
        return;
    }
    if (!jrn_record(&engine->jrn, "REMOVE", &engine->reg)) {
        out_error(out, "STATE", NULL);
        return;
    }
    int removed = 0;
    if (strcmp(kind, "idea") == 0) {
        removed = reg_remove_idea(&engine->reg, target);
    } else if (strcmp(kind, "page") == 0) {
        removed = reg_remove_page(&engine->reg, target);
    } else {
        removed = reg_remove_notebook(&engine->reg, target);
    }
    out_push(out, "OK REMOVE kind=%s id=%s items=%d", kind, target, removed);
}

void ops_cmd_rollback(Engine *engine, const Field *fields, int nfields, Output *out) {
    const char *required[] = {"steps"};
    FieldMap data;
    const char *error = NULL;
    if (!ops_decode(fields, nfields, required, 1, NULL, 0, &data, &error)) {
        out_error(out, error, NULL);
        return;
    }
    int64_t steps = 0;
    if (lex_parse_i64(lex_get(&data, "steps"), &steps) != ST_OK || steps < 1) {
        out_error(out, "ARG", NULL);
        return;
    }
    Registry restored;
    if (!jrn_rollback(&engine->jrn, &restored, (int)steps)) {
        out_error(out, "STATE", NULL);
        return;
    }
    engine->reg = restored;
    out_push(out, "OK ROLLBACK steps=%" PRId64 " seq=%" PRId64 " history=%d",
             steps, restored.seq, jrn_depth(&engine->jrn));
}
