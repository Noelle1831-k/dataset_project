#include "app.h"

bool build_record(char **args, int n, Media *rec, Reject *err) {
    if (!require_arity(n, 6, err)) {
        return false;
    }
    if (!valid_id(args[0])) {
        raise_error(err, "ID");
        return false;
    }
    if (!valid_name(args[1])) {
        raise_error(err, "NAME");
        return false;
    }
    if (!valid_kind(args[2])) {
        raise_error(err, "KIND");
        return false;
    }
    memset(rec, 0, sizeof(Media));
    snprintf(rec->id, sizeof(rec->id), "%s", args[0]);
    snprintf(rec->name, sizeof(rec->name), "%s", args[1]);
    snprintf(rec->kind, sizeof(rec->kind), "%s", args[2]);
    if (!read_int(args[3], 0, DUR_LIMIT, &rec->dur, err)) {
        return false;
    }
    if (!read_int(args[4], 0, SIZE_LIMIT, &rec->size, err)) {
        return false;
    }
    if (!read_int(args[5], DATE_FLOOR, DATE_CEIL, &rec->date, err)) {
        return false;
    }
    return true;
}

bool add_media(Store *st, char **args, int n, Reject *err) {
    Media rec;
    if (!build_record(args, n, &rec, err)) {
        return false;
    }
    if (find_media(st, rec.id) != NULL) {
        raise_error(err, "DUP");
        return false;
    }
    if (name_owner(st, rec.name, NULL) != NULL) {
        raise_error(err, "DUP");
        return false;
    }
    if (!insert_media(st, &rec, err)) {
        return false;
    }
    printf("OK ADD %s %d\n", rec.id, st->count);
    return true;
}

bool apply_field(Media *rec, const char *field, const char *token, Reject *err) {
    if (strcmp(field, "name") == 0) {
        if (!valid_name(token)) {
            raise_error(err, "NAME");
            return false;
        }
        snprintf(rec->name, sizeof(rec->name), "%s", token);
        return true;
    }
    if (strcmp(field, "kind") == 0) {
        if (!valid_kind(token)) {
            raise_error(err, "KIND");
            return false;
        }
        snprintf(rec->kind, sizeof(rec->kind), "%s", token);
        return true;
    }
    if (strcmp(field, "dur") == 0) {
        return read_int(token, 0, DUR_LIMIT, &rec->dur, err);
    }
    if (strcmp(field, "size") == 0) {
        return read_int(token, 0, SIZE_LIMIT, &rec->size, err);
    }
    return read_int(token, DATE_FLOOR, DATE_CEIL, &rec->date, err);
}

bool update_media(Store *st, char **args, int n, Reject *err) {
    if (!require_arity(n, 3, err)) {
        return false;
    }
    Media *rec = find_media(st, args[0]);
    if (rec == NULL) {
        raise_error(err, "NOID");
        return false;
    }
    if (!valid_field(args[1])) {
        raise_error(err, "FIELD");
        return false;
    }
    Media draft = *rec;
    if (!apply_field(&draft, args[1], args[2], err)) {
        return false;
    }
    if (strcmp(args[1], "name") == 0 && name_owner(st, draft.name, args[0]) != NULL) {
        raise_error(err, "DUP");
        return false;
    }
    *rec = draft;
    printf("OK UPD %s %d\n", args[0], st->count);
    return true;
}

bool delete_media(Store *st, char **args, int n, Reject *err) {
    if (!require_arity(n, 1, err)) {
        return false;
    }
    if (!remove_media(st, args[0])) {
        raise_error(err, "NOID");
        return false;
    }
    printf("OK DEL %s %d\n", args[0], st->count);
    return true;
}

void split_name(const char *name, char *stem, char *ext) {
    const char *dot = strrchr(name, '.');
    size_t len = strlen(name);
    size_t cut = len;
    if (dot != NULL && dot != name) {
        cut = (size_t)(dot - name);
    }
    memcpy(stem, name, cut);
    stem[cut] = '\0';
    snprintf(ext, NAME_LIMIT + 1, "%s", name + cut);
}

bool plan_rename(Store *st, char **args, int n, RenamePlan *plan, Reject *err) {
    if (!require_arity(n, 5, err)) {
        return false;
    }
    const char *prefix = decode_optional(args[0]);
    const char *suffix = decode_optional(args[1]);
    if (!check_affix(prefix, err)) {
        return false;
    }
    if (!check_affix(suffix, err)) {
        return false;
    }
    long long start = 0;
    long long step = 0;
    if (!parse_int(args[2], &start) || !parse_int(args[3], &step)) {
        raise_error(err, "ARG");
        return false;
    }
    if (start < 0 || start > 100000 || step < 1 || step > 1000) {
        raise_error(err, "RANGE");
        return false;
    }
    const char *kind = args[4];
    if (strcmp(kind, "ALL") != 0 && !valid_kind(kind)) {
        raise_error(err, "KIND");
        return false;
    }
    Media *matches[MAX_ITEMS];
    int total = by_kind(st, kind, matches);
    plan->count = 0;
    plan->start = start;
    plan->step = step;
    for (int pos = 0; pos < total; pos++) {
        char stem[NAME_LIMIT + 1];
        char ext[NAME_LIMIT + 1];
        char fresh[128];
        split_name(matches[pos]->name, stem, ext);
        snprintf(fresh, sizeof(fresh), "%s%s_%lld%s%s", prefix, stem,
                 start + (long long)pos * step, suffix, ext);
        if (strlen(fresh) > NAME_LIMIT) {
            raise_error(err, "RANGE");
            return false;
        }
        const char *owner = name_owner(st, fresh, NULL);
        if (owner != NULL && !in_matched(matches, total, owner)) {
            char code[64 + NAME_LIMIT];
            snprintf(code, sizeof(code), "CONFLICT %s", fresh);
            raise_error(err, code);
            return false;
        }
        for (int seen = 0; seen < plan->count; seen++) {
            if (strcmp(plan->steps[seen].name, fresh) == 0) {
                char code[64 + NAME_LIMIT];
                snprintf(code, sizeof(code), "CONFLICT %s", fresh);
                raise_error(err, code);
                return false;
            }
        }
        snprintf(plan->steps[plan->count].id, sizeof(plan->steps[plan->count].id), "%s",
                 matches[pos]->id);
        snprintf(plan->steps[plan->count].name, sizeof(plan->steps[plan->count].name), "%s", fresh);
        plan->count += 1;
    }
    return true;
}

bool apply_rename(Store *st, char **args, int n, Reject *err) {
    RenamePlan plan;
    plan.count = 0;
    plan.start = 0;
    plan.step = 0;
    if (!plan_rename(st, args, n, &plan, err)) {
        return false;
    }
    for (int i = 0; i < plan.count; i++) {
        Media *rec = find_media(st, plan.steps[i].id);
        if (rec == NULL) {
            continue;
        }
        snprintf(rec->name, sizeof(rec->name), "%s", plan.steps[i].name);
    }
    long long last = -1;
    if (plan.count > 0) {
        last = plan.start + (long long)(plan.count - 1) * plan.step;
    }
    printf("OK RENAME %d %lld\n", plan.count, last);
    return true;
}
