#include "app.h"

static void fail(const char *code) {
    printf("ERR %s\n", code);
}

void cmd_add(Store *store, History *history, Token *args, int argc) {
    if (argc != 5) {
        fail("ARG");
        return;
    }
    const char *kind = args[0];
    const char *habitat = args[1];
    const char *name = args[4];
    long long rarity = 0;
    long long count = 0;
    if (!parse_integer(args[2], &rarity) ||
        !parse_integer(args[3], &count) || !valid_name(name)) {
        fail("ARG");
        return;
    }
    if (!is_kind(kind) || !is_habitat(habitat)) {
        fail("DOMAIN");
        return;
    }
    if (rarity < 1 || rarity > 100 || count < 1 || count > 999) {
        fail("DOMAIN");
        return;
    }
    Entity *entity = store_add(store, kind, habitat, (int)rarity,
                               (int)count, name);
    if (entity == NULL) {
        fail("LIMIT");
        return;
    }
    record_add(history, entity->id);
    printf("OK %d\n", entity->id);
}

void cmd_update(Store *store, History *history, Token *args, int argc) {
    if (argc != 3) {
        fail("ARG");
        return;
    }
    int ident = 0;
    if (!parse_id(args[0], &ident)) {
        fail("ARG");
        return;
    }
    int index = store_find_index(store, ident);
    if (index < 0) {
        fail("MISSING");
        return;
    }
    const char *field = args[1];
    const char *value = args[2];
    if (!is_field(field)) {
        fail("DOMAIN");
        return;
    }
    Entity before = store->items[index];
    Entity updated = before;
    if (strcmp(field, "kind") == 0) {
        if (!is_kind(value)) {
            fail("DOMAIN");
            return;
        }
        copy_text(updated.kind, sizeof(updated.kind), value);
    } else if (strcmp(field, "habitat") == 0) {
        if (!is_habitat(value)) {
            fail("DOMAIN");
            return;
        }
        copy_text(updated.habitat, sizeof(updated.habitat), value);
    } else if (strcmp(field, "rarity") == 0) {
        long long number = 0;
        if (!parse_integer(value, &number)) {
            fail("ARG");
            return;
        }
        if (number < 1 || number > 100) {
            fail("DOMAIN");
            return;
        }
        updated.rarity = (int)number;
    } else if (strcmp(field, "count") == 0) {
        long long number = 0;
        if (!parse_integer(value, &number)) {
            fail("ARG");
            return;
        }
        if (number < 1 || number > 999) {
            fail("DOMAIN");
            return;
        }
        updated.count = (int)number;
    } else {
        if (!valid_name(value)) {
            fail("ARG");
            return;
        }
        copy_text(updated.name, sizeof(updated.name), value);
    }
    record_update(history, index, &before);
    store_replace(store, index, &updated);
    printf("OK %d\n", ident);
}

void cmd_delete(Store *store, History *history, Token *args, int argc) {
    if (argc != 1) {
        fail("ARG");
        return;
    }
    int ident = 0;
    if (!parse_id(args[0], &ident)) {
        fail("ARG");
        return;
    }
    int index = store_find_index(store, ident);
    if (index < 0) {
        fail("MISSING");
        return;
    }
    Entity removed;
    if (!store_remove(store, index, &removed)) {
        fail("MISSING");
        return;
    }
    record_delete(history, index, &removed);
    printf("OK %d\n", ident);
}
