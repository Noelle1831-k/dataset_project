#include "common.h"

void ops_init(OperationEngine *engine) {
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
}

void ops_free(OperationEngine *engine) {
    reg_free(&engine->registry);
    jrn_free(&engine->journal);
}

static StatusCode commit_snapshot(OperationEngine *engine) {
    return jrn_record(&engine->journal, &engine->registry) ? ST_OK : ST_RANGE;
}

static StatusCode op_create(OperationEngine *engine, const Command *command,
                            char *output, size_t cap) {
    Template layout;
    StatusCode status = dom_make_template(command, &layout);
    if (status != ST_OK) {
        return status;
    }
    if (reg_get_template(&engine->registry, layout.id) != NULL) {
        return ST_EXISTS;
    }
    status = commit_snapshot(engine);
    if (status != ST_OK) {
        return status;
    }
    status = reg_add_template(&engine->registry, &layout);
    if (status != ST_OK) {
        return status;
    }
    snprintf(output, cap, "OK CREATE id=%s slots=%" PRId64,
             layout.id, layout.capacity);
    return ST_OK;
}

static StatusCode op_place(OperationEngine *engine, const Command *command,
                           char *output, size_t cap) {
    Template *layout = NULL;
    Photo photo;
    StatusCode status = ST_OK;
    if (!lex_has(command, "template")) {
        return ST_SYNTAX;
    }
    layout = reg_get_template(&engine->registry, lex_get(command, "template"));
    if (layout == NULL) {
        return ST_NOT_FOUND;
    }
    status = dom_make_photo(command, layout, &photo);
    if (status != ST_OK) {
        return status;
    }
    if (reg_get_photo(&engine->registry, photo.id) != NULL) {
        return ST_EXISTS;
    }
    if (reg_slot_used(&engine->registry, photo.template_id, photo.slot)) {
        return ST_FULL;
    }
    status = commit_snapshot(engine);
    if (status != ST_OK) {
        return status;
    }
    status = reg_add_photo(&engine->registry, &photo);
    if (status != ST_OK) {
        return status;
    }
    snprintf(output, cap, "OK PLACE id=%s template=%s slot=%" PRId64 " area=%" PRId64,
             photo.id, photo.template_id, photo.slot, dom_photo_area(&photo));
    return ST_OK;
}

static StatusCode op_adjust(OperationEngine *engine, const Command *command,
                            char *output, size_t cap) {
    Photo candidate;
    Photo *photo = NULL;
    Template *layout = NULL;
    char frame[MAX_VALUE];
    StatusCode status = lex_require(command, "id", "x,y,w,h");
    if (status != ST_OK) {
        return status;
    }
    photo = reg_get_photo(&engine->registry, lex_get(command, "id"));
    if (photo == NULL) {
        return ST_NOT_FOUND;
    }
    layout = reg_get_template(&engine->registry, photo->template_id);
    if (layout == NULL) {
        return ST_NOT_FOUND;
    }
    status = dom_adjust_photo(photo, command, &candidate);
    if (status != ST_OK) {
        return status;
    }
    status = dom_check_frame(candidate.x, candidate.y, candidate.w, candidate.h,
                             layout->canvas_w, layout->canvas_h);
    if (status != ST_OK) {
        return status;
    }
    status = commit_snapshot(engine);
    if (status != ST_OK) {
        return status;
    }
    status = reg_replace_photo(&engine->registry, &candidate);
    if (status != ST_OK) {
        return status;
    }
    dom_frame_text(&candidate, frame, sizeof(frame));
    snprintf(output, cap, "OK ADJUST id=%s frame=%s area=%" PRId64,
             candidate.id, frame, dom_photo_area(&candidate));
    return ST_OK;
}

static StatusCode op_style(OperationEngine *engine, const Command *command,
                           char *output, size_t cap) {
    Photo candidate;
    Photo *photo = NULL;
    if (!lex_has(command, "id")) {
        return ST_SYNTAX;
    }
    photo = reg_get_photo(&engine->registry, lex_get(command, "id"));
    if (photo == NULL) {
        return ST_NOT_FOUND;
    }
    StatusCode status = dom_style_photo(photo, command, &candidate);
    if (status != ST_OK) {
        return status;
    }
    status = commit_snapshot(engine);
    if (status != ST_OK) {
        return status;
    }
    status = reg_replace_photo(&engine->registry, &candidate);
    if (status != ST_OK) {
        return status;
    }
    snprintf(output, cap, "OK STYLE id=%s border=%" PRId64 " effect=%s",
             candidate.id, candidate.border, candidate.effect);
    return ST_OK;
}

static StatusCode op_rollback(OperationEngine *engine, const Command *command,
                              char *output, size_t cap) {
    int64_t steps = 1;
    int64_t actual = 0;
    StatusCode status = lex_require(command, NULL, "steps");
    if (status != ST_OK) {
        return status;
    }
    if (lex_has(command, "steps")) {
        status = lex_int(lex_get(command, "steps"), 1, 100, &steps);
        if (status != ST_OK) {
            return status;
        }
    }
    status = jrn_rollback(&engine->journal, &engine->registry, steps, &actual);
    if (status != ST_OK) {
        return status;
    }
    snprintf(output, cap, "OK ROLLBACK steps=%" PRId64 " remaining=%" PRId64,
             actual, jrn_remaining(&engine->journal));
    return ST_OK;
}

StatusCode ops_apply(OperationEngine *engine, const Command *command,
                     char *output, size_t cap) {
    if (strcmp(command->name, "CREATE") == 0) {
        return op_create(engine, command, output, cap);
    }
    if (strcmp(command->name, "PLACE") == 0) {
        return op_place(engine, command, output, cap);
    }
    if (strcmp(command->name, "ADJUST") == 0) {
        return op_adjust(engine, command, output, cap);
    }
    if (strcmp(command->name, "STYLE") == 0) {
        return op_style(engine, command, output, cap);
    }
    if (strcmp(command->name, "ROLLBACK") == 0) {
        return op_rollback(engine, command, output, cap);
    }
    return ST_SYNTAX;
}
