#include "app.h"

static Outcome blank_outcome(void) {
    Outcome out;
    memset(&out, 0, sizeof(out));
    return out;
}

static Outcome fail_out(const char *code) {
    Outcome out = blank_outcome();
    snprintf(out.err, sizeof(out.err), "%s", code);
    return out;
}

static Outcome ok_out(const char *action, int id, const char *reply) {
    Outcome out = blank_outcome();
    snprintf(out.action, sizeof(out.action), "%s", action);
    out.id = id;
    snprintf(out.reply, sizeof(out.reply), "%s", reply);
    return out;
}

static void set_text(char *dest, int size, const char *src) {
    snprintf(dest, (size_t)size, "%s", src);
}

Outcome mut_add(Store *store, char **tokens, int ntokens) {
    Outcome out;
    int rid = 0;
    long long ts = 0;
    Record rec;
    char reply[80];
    if (ntokens < 7) {
        return fail_out("ARG");
    }
    if (!parse_pos_id(tokens[1], &rid)) {
        return fail_out("ID");
    }
    if (!valid_slug(tokens[2], 32)) {
        return fail_out("PROJ");
    }
    if (!valid_slug(tokens[3], 32)) {
        return fail_out("MOD");
    }
    if (severity_weight(tokens[4]) < 1) {
        return fail_out("SEV");
    }
    if (!parse_int_token(tokens[5], &ts) || ts < 0 || ts > MAX_TS) {
        return fail_out("TS");
    }
    memset(&rec, 0, sizeof(rec));
    if (!parse_message(tokens, ntokens, 6, rec.msg, MAX_MSG)) {
        return fail_out("MSG");
    }
    if (store_has(store, rid)) {
        return fail_out("DUP");
    }
    if (store_is_full(store)) {
        return fail_out("FULL");
    }
    rec.id = rid;
    set_text(rec.project, MAX_SLUG, tokens[2]);
    set_text(rec.module, MAX_SLUG, tokens[3]);
    set_text(rec.sev, MAX_SEV, tokens[4]);
    rec.ts = ts;
    set_text(rec.status, 16, "open");
    store_put(store, &rec);
    snprintf(reply, sizeof(reply), "OK %d", rid);
    out = ok_out("ADD", rid, reply);
    snprintf(out.inv.op, sizeof(out.inv.op), "DEL");
    out.inv.id = rid;
    out.inv.has_rec = 0;
    out.has_inverse = 1;
    return out;
}

Outcome mut_update(Store *store, char **tokens, int ntokens) {
    Outcome out;
    int rid = 0;
    long long ts = 0;
    char msg[MAX_MSG];
    char reply[80];
    Record *rec = NULL;
    if (ntokens < 5) {
        return fail_out("ARG");
    }
    if (!parse_pos_id(tokens[1], &rid)) {
        return fail_out("ID");
    }
    if (severity_weight(tokens[2]) < 1) {
        return fail_out("SEV");
    }
    if (!parse_int_token(tokens[3], &ts) || ts < 0 || ts > MAX_TS) {
        return fail_out("TS");
    }
    memset(msg, 0, sizeof(msg));
    if (!parse_message(tokens, ntokens, 4, msg, MAX_MSG)) {
        return fail_out("MSG");
    }
    rec = store_get(store, rid);
    if (rec == NULL) {
        return fail_out("NOENT");
    }
    out = blank_outcome();
    snprintf(out.inv.op, sizeof(out.inv.op), "FIELDS");
    out.inv.id = rid;
    set_text(out.inv.sev, MAX_SEV, rec->sev);
    out.inv.ts = rec->ts;
    set_text(out.inv.msg, MAX_MSG, rec->msg);
    out.inv.has_rec = 0;
    out.has_inverse = 1;
    set_text(rec->sev, MAX_SEV, tokens[2]);
    rec->ts = ts;
    set_text(rec->msg, MAX_MSG, msg);
    snprintf(reply, sizeof(reply), "OK %d", rid);
    out.err[0] = '\0';
    snprintf(out.action, sizeof(out.action), "UPDATE");
    out.id = rid;
    snprintf(out.reply, sizeof(out.reply), "%s", reply);
    return out;
}

Outcome mut_tag(Store *store, char **tokens, int ntokens) {
    Outcome out;
    int rid = 0;
    int i = 0;
    int dup = 0;
    char reply[80];
    Record *rec = NULL;
    if (ntokens != 3) {
        return fail_out("ARG");
    }
    if (!parse_pos_id(tokens[1], &rid)) {
        return fail_out("ID");
    }
    if (!valid_tag(tokens[2])) {
        return fail_out("TAG");
    }
    rec = store_get(store, rid);
    if (rec == NULL) {
        return fail_out("NOENT");
    }
    for (i = 0; i < rec->ntags; i += 1) {
        if (strcmp(rec->tags[i], tokens[2]) == 0) {
            dup = 1;
            break;
        }
    }
    snprintf(reply, sizeof(reply), "OK %d %d", rid, rec->ntags);
    if (dup) {
        return ok_out("TAG", rid, reply);
    }
    if (rec->ntags >= MAX_TAGS) {
        return fail_out("CAP");
    }
    set_text(rec->tags[rec->ntags], MAX_TAG_LEN, tokens[2]);
    rec->ntags += 1;
    snprintf(reply, sizeof(reply), "OK %d %d", rid, rec->ntags);
    out = ok_out("TAG", rid, reply);
    snprintf(out.inv.op, sizeof(out.inv.op), "RMTAG");
    out.inv.id = rid;
    set_text(out.inv.tag, MAX_TAG_LEN, tokens[2]);
    out.inv.has_rec = 0;
    out.has_inverse = 1;
    return out;
}

Outcome mut_untag(Store *store, char **tokens, int ntokens) {
    Outcome out;
    int rid = 0;
    int i = 0;
    int at = -1;
    char reply[80];
    Record *rec = NULL;
    if (ntokens != 3) {
        return fail_out("ARG");
    }
    if (!parse_pos_id(tokens[1], &rid)) {
        return fail_out("ID");
    }
    if (!valid_tag(tokens[2])) {
        return fail_out("TAG");
    }
    rec = store_get(store, rid);
    if (rec == NULL) {
        return fail_out("NOENT");
    }
    for (i = 0; i < rec->ntags; i += 1) {
        if (strcmp(rec->tags[i], tokens[2]) == 0) {
            at = i;
            break;
        }
    }
    if (at < 0) {
        return fail_out("NOENT");
    }
    for (i = at; i + 1 < rec->ntags; i += 1) {
        set_text(rec->tags[i], MAX_TAG_LEN, rec->tags[i + 1]);
    }
    rec->ntags -= 1;
    snprintf(reply, sizeof(reply), "OK %d %d", rid, rec->ntags);
    out = ok_out("UNTAG", rid, reply);
    snprintf(out.inv.op, sizeof(out.inv.op), "ADDTAG");
    out.inv.id = rid;
    set_text(out.inv.tag, MAX_TAG_LEN, tokens[2]);
    out.inv.has_rec = 0;
    out.has_inverse = 1;
    return out;
}

static Outcome mut_status(Store *store, char **tokens, int ntokens, const char *target) {
    Outcome out;
    int rid = 0;
    char reply[80];
    char old[16];
    Record *rec = NULL;
    if (ntokens != 2) {
        return fail_out("ARG");
    }
    if (!parse_pos_id(tokens[1], &rid)) {
        return fail_out("ID");
    }
    rec = store_get(store, rid);
    if (rec == NULL) {
        return fail_out("NOENT");
    }
    if (strcmp(rec->status, target) == 0) {
        return fail_out("STATE");
    }
    set_text(old, 16, rec->status);
    set_text(rec->status, 16, target);
    snprintf(reply, sizeof(reply), "OK %d", rid);
    if (strcmp(target, "resolved") == 0) {
        out = ok_out("RESOLVE", rid, reply);
    } else {
        out = ok_out("REOPEN", rid, reply);
    }
    snprintf(out.inv.op, sizeof(out.inv.op), "STATUS");
    out.inv.id = rid;
    set_text(out.inv.status, 16, old);
    out.inv.has_rec = 0;
    out.has_inverse = 1;
    return out;
}

Outcome mut_resolve(Store *store, char **tokens, int ntokens) {
    return mut_status(store, tokens, ntokens, "resolved");
}

Outcome mut_reopen(Store *store, char **tokens, int ntokens) {
    return mut_status(store, tokens, ntokens, "open");
}

Outcome mut_del(Store *store, char **tokens, int ntokens) {
    Outcome out;
    int rid = 0;
    Record rec;
    char reply[80];
    if (ntokens != 2) {
        return fail_out("ARG");
    }
    if (!parse_pos_id(tokens[1], &rid)) {
        return fail_out("ID");
    }
    memset(&rec, 0, sizeof(rec));
    if (!store_drop(store, rid, &rec)) {
        return fail_out("NOENT");
    }
    snprintf(reply, sizeof(reply), "OK %d", rid);
    out = ok_out("DEL", rid, reply);
    snprintf(out.inv.op, sizeof(out.inv.op), "RESTORE");
    out.inv.id = rid;
    out.inv.rec = rec;
    out.inv.has_rec = 1;
    out.has_inverse = 1;
    return out;
}
