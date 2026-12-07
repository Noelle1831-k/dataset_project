#include "app.h"

static int compare_rid(const void *left, const void *right) {
    const Realm *a = *(const Realm *const *)left;
    const Realm *b = *(const Realm *const *)right;
    if (a->rid < b->rid) {
        return -1;
    }
    if (a->rid > b->rid) {
        return 1;
    }
    return 0;
}

void cmd_list(Store *store, char **args, int argc) {
    if (!store->active) {
        print_err("UNINIT");
        return;
    }
    if (argc > 1) {
        print_err("ARG");
        return;
    }
    int owner = -1;
    if (argc == 1) {
        owner = parse_owner(args[0]);
        if (owner < 0) {
            print_err("ARG");
            return;
        }
    }
    Realm *rows[MAX_REALMS];
    int count = 0;
    for (int i = 0; i < store->count; i += 1) {
        if (owner >= 0 && store->realms[i].owner != owner) {
            continue;
        }
        rows[count] = &store->realms[i];
        count += 1;
    }
    qsort(rows, (size_t)count, sizeof(Realm *), compare_rid);
    printf("LIST %d\n", count);
    for (int i = 0; i < count; i += 1) {
        Realm *realm = rows[i];
        printf("%d %s %s %d %d %d %d\n", realm->rid, realm->name,
               terrain_name(realm->terrain), realm->owner, realm->troops,
               realm->gold, realm->defense);
    }
}

int find_owned(Store *store, Realm **rows) {
    int count = 0;
    for (int i = 0; i < store->count; i += 1) {
        if (store->realms[i].owner == 1) {
            rows[count] = &store->realms[i];
            count += 1;
        }
    }
    return count;
}
