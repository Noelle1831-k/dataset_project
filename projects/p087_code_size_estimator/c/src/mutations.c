#include "app.h"

const char *apply_add(Store *store, char *parts[], int count) {
    AddArgs args;
    FileEntry entry;
    const char *err = parse_add(parts, count, &args);
    if (err != NULL) {
        return err;
    }
    if (store_has(store, args.id)) {
        return "DUP_ID";
    }
    if (store_size(store) >= MAX_FILES) {
        return "CAP";
    }
    entry = make_entry(args.id, args.lang, args.kind,
                       args.loc, args.blank, args.comment, args.cplx);
    store_put(store, &entry);
    return NULL;
}

const char *apply_set(Store *store, char *parts[], int count) {
    SetArgs args;
    FileEntry *current = NULL;
    FileEntry updated;
    const char *err = parse_set(parts, count, &args);
    if (err != NULL) {
        return err;
    }
    current = store_get(store, args.id);
    if (current == NULL) {
        return "NO_ID";
    }
    updated = *current;
    if (strcmp(args.field, "lang") == 0) {
        copy_text(updated.lang, sizeof(updated.lang), args.text);
    } else if (strcmp(args.field, "kind") == 0) {
        copy_text(updated.kind, sizeof(updated.kind), args.text);
    } else if (strcmp(args.field, "loc") == 0) {
        updated.loc = args.number;
    } else if (strcmp(args.field, "blank") == 0) {
        updated.blank = args.number;
    } else if (strcmp(args.field, "comment") == 0) {
        updated.comment = args.number;
    } else {
        updated.cplx = args.number;
    }
    if (!valid_entry(&updated)) {
        return "RANGE";
    }
    store_put(store, &updated);
    return NULL;
}

const char *apply_del(Store *store, char *parts[], int count) {
    if (count != 2) {
        return "ARGS";
    }
    if (!token_ok(parts[1])) {
        return "ID";
    }
    if (!store_remove(store, parts[1])) {
        return "NO_ID";
    }
    return NULL;
}
