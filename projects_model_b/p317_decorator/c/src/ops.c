#include "common.h"

static void upper_copy(const char *src, char *dest) {
    while (*src != '\0') {
        *dest = (char)toupper((unsigned char)*src);
        src++;
        dest++;
    }
    *dest = '\0';
}

static void lower_copy(const char *src, char *dest) {
    while (*src != '\0') {
        *dest = (char)tolower((unsigned char)*src);
        src++;
        dest++;
    }
    *dest = '\0';
}

static StatusCode ops_define(Engine *engine, const char *args[], int count) {
    StatusCode status = lex_expect(count, 5, 5);
    if (status != ST_OK) {
        return status;
    }
    const char *ident = NULL;
    status = lex_word(args[0], MAX_WORD, &ident);
    if (status != ST_OK) {
        return status;
    }
    const char *kind_token = NULL;
    status = lex_word(args[1], 8, &kind_token);
    if (status != ST_OK) {
        return status;
    }
    char kind[9];
    upper_copy(kind_token, kind);
    if (!dom_known_kind(kind)) {
        return ST_BAD_ARG;
    }
    int64_t width_value = 0;
    int64_t height_value = 0;
    int64_t ink_value = 0;
    status = lex_int_in(args[2], MIN_SIDE, MAX_SIDE, &width_value);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int_in(args[3], MIN_SIDE, MAX_SIDE, &height_value);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int_in(args[4], MIN_INK, MAX_INK, &ink_value);
    if (status != ST_OK) {
        return status;
    }
    Motif motif;
    memset(&motif, 0, sizeof(motif));
    strcpy(motif.ident, ident);
    strcpy(motif.kind, kind);
    motif.width = (int)width_value;
    motif.height = (int)height_value;
    motif.ink = (int)ink_value;
    motif.area = motif.width * motif.height;
    Motif *stored = NULL;
    status = reg_add_motif(engine->registry, &motif, &stored);
    if (status != ST_OK) {
        return status;
    }
    printf("OK DEFINE id=%s kind=%s w=%d h=%d ink=%d area=%d\n", stored->ident,
           stored->kind, stored->width, stored->height, stored->ink, stored->area);
    return ST_OK;
}

static StatusCode ops_frame(Engine *engine, const char *args[], int count) {
    StatusCode status = lex_expect(count, 3, 3);
    if (status != ST_OK) {
        return status;
    }
    const char *name = NULL;
    status = lex_word(args[0], MAX_WORD, &name);
    if (status != ST_OK) {
        return status;
    }
    int64_t width_value = 0;
    int64_t height_value = 0;
    status = lex_int_in(args[1], MIN_SIDE, MAX_SIDE, &width_value);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int_in(args[2], MIN_SIDE, MAX_SIDE, &height_value);
    if (status != ST_OK) {
        return status;
    }
    Panel *panel = NULL;
    status = reg_add_panel(engine->registry, name, (int)width_value,
                           (int)height_value, &panel);
    if (status != ST_OK) {
        return status;
    }
    printf("OK FRAME panel=%s w=%d h=%d area=%" PRId64 "\n", panel->name,
           panel->width, panel->height, dom_panel_area(panel));
    return ST_OK;
}

static StatusCode ops_apply(Engine *engine, const char *args[], int count) {
    StatusCode status = lex_expect(count, 5, 5);
    if (status != ST_OK) {
        return status;
    }
    const char *panel_name = NULL;
    status = lex_word(args[0], MAX_WORD, &panel_name);
    if (status != ST_OK) {
        return status;
    }
    Panel *panel = NULL;
    status = reg_get_panel(engine->registry, panel_name, &panel);
    if (status != ST_OK) {
        return status;
    }
    const char *motif_name = NULL;
    status = lex_word(args[1], MAX_WORD, &motif_name);
    if (status != ST_OK) {
        return status;
    }
    Motif *motif = NULL;
    status = reg_get_motif(engine->registry, motif_name, &motif);
    if (status != ST_OK) {
        return status;
    }
    int64_t x_value = 0;
    int64_t y_value = 0;
    int64_t scale_value = 0;
    status = lex_int_in(args[2], 0, MAX_SIDE, &x_value);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int_in(args[3], 0, MAX_SIDE, &y_value);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int_in(args[4], MIN_SCALE, MAX_SCALE, &scale_value);
    if (status != ST_OK) {
        return status;
    }
    int x = (int)x_value;
    int y = (int)y_value;
    int scale = (int)scale_value;
    int eff_w = dom_effective(motif->width, scale);
    int eff_h = dom_effective(motif->height, scale);
    if (!dom_fits(panel->width, panel->height, x, y, eff_w, eff_h)) {
        return ST_BAD_ARG;
    }
    if (panel->count >= MAX_SLOTS) {
        return ST_LIMIT;
    }
    jrn_record(engine->journal, panel);
    Placement placement;
    memset(&placement, 0, sizeof(placement));
    placement.slot = panel->next_slot;
    strcpy(placement.motif, motif->ident);
    placement.x = x;
    placement.y = y;
    placement.scale = scale;
    placement.ink = motif->ink;
    placement.width = motif->width;
    placement.height = motif->height;
    panel->placements[panel->count] = placement;
    panel->count++;
    panel->next_slot++;
    engine->registry->applies++;
    int64_t coverage = dom_area_bps(&placement) / dom_panel_area(panel);
    printf("OK APPLY panel=%s slot=%d motif=%s x=%d y=%d scale=%d eff_w=%d "
           "eff_h=%d cov_bps=%" PRId64 "\n",
           panel->name, placement.slot, motif->ident, x, y, scale, eff_w, eff_h,
           coverage);
    return ST_OK;
}

static StatusCode ops_customize(Engine *engine, const char *args[], int count) {
    StatusCode status = lex_expect(count, 4, 4);
    if (status != ST_OK) {
        return status;
    }
    const char *panel_name = NULL;
    status = lex_word(args[0], MAX_WORD, &panel_name);
    if (status != ST_OK) {
        return status;
    }
    Panel *panel = NULL;
    status = reg_get_panel(engine->registry, panel_name, &panel);
    if (status != ST_OK) {
        return status;
    }
    int64_t slot_value = 0;
    status = lex_int_in(args[1], 1, MAX_SIDE, &slot_value);
    if (status != ST_OK) {
        return status;
    }
    const char *field_token = NULL;
    status = lex_word(args[2], 8, &field_token);
    if (status != ST_OK) {
        return status;
    }
    char field[9];
    lower_copy(field_token, field);
    StatusCode slot_status = ST_OK;
    int index = reg_slot_index(panel, (int)slot_value, &slot_status);
    if (index < 0) {
        return slot_status;
    }
    int slot = (int)slot_value;
    if (strcmp(field, "remove") == 0) {
        jrn_record(engine->journal, panel);
        memmove(&panel->placements[index], &panel->placements[index + 1],
                sizeof(Placement) * (size_t)(panel->count - index - 1));
        panel->count--;
        engine->registry->removes++;
        printf("OK CUSTOMIZE panel=%s slot=%d field=remove remaining=%d\n",
               panel->name, slot, panel->count);
        return ST_OK;
    }
    if (strcmp(field, "ink") != 0 && strcmp(field, "scale") != 0 &&
        strcmp(field, "x") != 0 && strcmp(field, "y") != 0) {
        return ST_BAD_ARG;
    }
    int64_t value = 0;
    if (strcmp(field, "ink") == 0) {
        status = lex_int_in(args[3], MIN_INK, MAX_INK, &value);
    } else if (strcmp(field, "scale") == 0) {
        status = lex_int_in(args[3], MIN_SCALE, MAX_SCALE, &value);
    } else {
        status = lex_int_in(args[3], 0, MAX_SIDE, &value);
    }
    if (status != ST_OK) {
        return status;
    }
    Placement updated = panel->placements[index];
    if (strcmp(field, "ink") == 0) {
        updated.ink = (int)value;
    } else if (strcmp(field, "scale") == 0) {
        updated.scale = (int)value;
    } else if (strcmp(field, "x") == 0) {
        updated.x = (int)value;
    } else {
        updated.y = (int)value;
    }
    int eff_w = dom_effective(updated.width, updated.scale);
    int eff_h = dom_effective(updated.height, updated.scale);
    if (!dom_fits(panel->width, panel->height, updated.x, updated.y, eff_w, eff_h)) {
        return ST_BAD_ARG;
    }
    jrn_record(engine->journal, panel);
    panel->placements[index] = updated;
    engine->registry->customizes++;
    printf("OK CUSTOMIZE panel=%s slot=%d field=%s value=%d eff_w=%d eff_h=%d\n",
           panel->name, slot, field, (int)value, eff_w, eff_h);
    return ST_OK;
}

static StatusCode ops_rollback(Engine *engine, const char *args[], int count) {
    StatusCode status = lex_expect(count, 2, 2);
    if (status != ST_OK) {
        return status;
    }
    const char *panel_name = NULL;
    status = lex_word(args[0], MAX_WORD, &panel_name);
    if (status != ST_OK) {
        return status;
    }
    Panel *panel = NULL;
    status = reg_get_panel(engine->registry, panel_name, &panel);
    if (status != ST_OK) {
        return status;
    }
    int64_t steps = 0;
    status = lex_int_in(args[1], 1, MAX_SIDE, &steps);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_rollback(engine->journal, panel, (int)steps);
    if (status != ST_OK) {
        return status;
    }
    engine->registry->rollbacks++;
    printf("OK ROLLBACK panel=%s reverted=%" PRId64 " depth=%d placements=%d\n",
           panel->name, steps, jrn_levels(engine->journal, panel->index),
           panel->count);
    return ST_OK;
}

static StatusCode ops_filter(Engine *engine, const char *args[], int count) {
    StatusCode status = lex_expect(count, 1, 3);
    if (status != ST_OK) {
        return status;
    }
    const char *kind_token = NULL;
    status = lex_word(args[0], 8, &kind_token);
    if (status != ST_OK) {
        return status;
    }
    char kind[9];
    upper_copy(kind_token, kind);
    if (strcmp(kind, "ANY") != 0 && !dom_known_kind(kind)) {
        return ST_BAD_ARG;
    }
    int low = MIN_INK;
    int high = MAX_INK;
    int64_t value = 0;
    if (count > 1) {
        status = lex_int_in(args[1], MIN_INK, MAX_INK, &value);
        if (status != ST_OK) {
            return status;
        }
        low = (int)value;
    }
    if (count > 2) {
        status = lex_int_in(args[2], MIN_INK, MAX_INK, &value);
        if (status != ST_OK) {
            return status;
        }
        high = (int)value;
    }
    if (low > high) {
        return ST_BAD_ARG;
    }
    Motif library[MAX_MOTIFS];
    int total = reg_library(engine->registry, library, MAX_MOTIFS);
    int kept = srch_filter(library, total, kind, low, high);
    printf("OK FILTER kind=%s min_ink=%d max_ink=%d count=%d\n", kind, low, high,
           kept);
    char buffer[256];
    for (int index = 0; index < kept; index++) {
        met_render_motif(buffer, sizeof(buffer), &library[index]);
        printf("%s\n", buffer);
    }
    return kept == 0 ? ST_EMPTY : ST_OK;
}

static StatusCode ops_report(Engine *engine, const char *args[], int count) {
    StatusCode status = lex_expect(count, 1, 2);
    if (status != ST_OK) {
        return status;
    }
    const char *panel_name = NULL;
    status = lex_word(args[0], MAX_WORD, &panel_name);
    if (status != ST_OK) {
        return status;
    }
    Panel *panel = NULL;
    status = reg_get_panel(engine->registry, panel_name, &panel);
    if (status != ST_OK) {
        return status;
    }
    int top_k = 3;
    if (count > 1) {
        int64_t value = 0;
        status = lex_int_in(args[1], -MAX_SIDE, MAX_SIDE, &value);
        if (status != ST_OK) {
            return status;
        }
        top_k = (int)value;
        if (top_k < 1) {
            top_k = 1;
        }
        if (top_k > 10) {
            top_k = 10;
        }
    }
    met_report(panel, top_k);
    return panel->count == 0 ? ST_EMPTY : ST_OK;
}

StatusCode ops_dispatch(Engine *engine, char *line) {
    char *tokens[MAX_TOKENS];
    int count = lex_split(line, tokens, MAX_TOKENS);
    if (count < 0) {
        return ST_BAD_SYNTAX;
    }
    if (count == 0) {
        return ST_OK;
    }
    char command[MAX_CMD + 1];
    StatusCode status = lex_command(tokens[0], command);
    if (status != ST_OK) {
        return status;
    }
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        return ST_STOP;
    }
    const char *args[MAX_TOKENS];
    for (int index = 1; index < count; index++) {
        args[index - 1] = tokens[index];
    }
    if (strcmp(command, "DEFINE") == 0) {
        return ops_define(engine, args, count - 1);
    }
    if (strcmp(command, "FRAME") == 0) {
        return ops_frame(engine, args, count - 1);
    }
    if (strcmp(command, "APPLY") == 0) {
        return ops_apply(engine, args, count - 1);
    }
    if (strcmp(command, "CUSTOMIZE") == 0) {
        return ops_customize(engine, args, count - 1);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        return ops_rollback(engine, args, count - 1);
    }
    if (strcmp(command, "FILTER") == 0) {
        return ops_filter(engine, args, count - 1);
    }
    if (strcmp(command, "REPORT") == 0) {
        return ops_report(engine, args, count - 1);
    }
    return ST_UNKNOWN;
}
