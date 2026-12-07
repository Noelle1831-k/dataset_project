#include "app.h"

static void pp_assign(Item *item, const ModifySpec *spec) {
    if (strcmp(spec->field, "layer") == 0) {
        item->layer = spec->number;
    } else if (strcmp(spec->field, "x") == 0) {
        item->x = spec->number;
    } else if (strcmp(spec->field, "y") == 0) {
        item->y = spec->number;
    } else if (strcmp(spec->field, "w") == 0) {
        item->w = spec->number;
    } else if (strcmp(spec->field, "h") == 0) {
        item->h = spec->number;
    } else if (strcmp(spec->field, "color") == 0) {
        snprintf(item->color, PP_COLOR_SIZE, "%s", spec->text);
    } else if (strcmp(spec->field, "brush") == 0) {
        snprintf(item->brush, PP_NAME_SIZE, "%s", spec->text);
    } else if (strcmp(spec->field, "size") == 0) {
        item->size = spec->number;
    } else if (strcmp(spec->field, "opacity") == 0) {
        item->opacity = spec->number;
    } else {
        snprintf(item->blend, PP_NAME_SIZE, "%s", spec->text);
    }
}

void pp_add_stroke(Store *state, char **args, int count) {
    Item item;
    const char *err = NULL;
    int index = 0;
    memset(&item, 0, sizeof(item));
    if (!pp_parse_stroke(args, count, &item, &err)) {
        printf("%s\n", err);
        return;
    }
    index = pp_find_item(state, item.id);
    if (index >= 0) {
        printf("ERR DUPLICATE\n");
        return;
    }
    if (!pp_insert_item(state, &item)) {
        printf("ERR RANGE\n");
        return;
    }
    pp_record(state, PP_ACTION_ADD, item.id, &item);
    printf("OK STROKE %s\n", item.id);
}

void pp_modify_stroke(Store *state, char **args, int count) {
    ModifySpec spec;
    const char *err = NULL;
    int index = 0;
    Item previous;
    memset(&spec, 0, sizeof(spec));
    if (!pp_parse_modify(args, count, &spec, &err)) {
        printf("%s\n", err);
        return;
    }
    index = pp_find_item(state, spec.id);
    if (index < 0) {
        printf("ERR NOTFOUND\n");
        return;
    }
    if (pp_item_matches(&state->items[index], &spec)) {
        printf("OK MODIFY %s\n", spec.id);
        return;
    }
    previous = state->items[index];
    pp_record(state, PP_ACTION_UPDATE, spec.id, &previous);
    pp_assign(&state->items[index], &spec);
    printf("OK MODIFY %s\n", spec.id);
}

void pp_delete_stroke(Store *state, char **args, int count) {
    int index = 0;
    Item previous;
    if (count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!pp_valid_id(args[0])) {
        printf("ERR ID\n");
        return;
    }
    index = pp_find_item(state, args[0]);
    if (index < 0) {
        printf("ERR NOTFOUND\n");
        return;
    }
    previous = state->items[index];
    pp_remove_item(state, args[0]);
    pp_record(state, PP_ACTION_DELETE, args[0], &previous);
    printf("OK DELETE %s\n", args[0]);
}
