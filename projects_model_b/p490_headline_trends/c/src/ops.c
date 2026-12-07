#include "common.h"

static const char *const REG_KEYS[5] = {"id", "cat", "sent", "reads", "shares"};
static const char *const REMOVE_KEYS[1] = {"id"};
static const char *const ROLLBACK_KEYS[1] = {"n"};

static void ops_error(Out *out, StatusCode code) {
  out_add(out, "ERR %s", dom_status_code(code));
}

static bool ops_key_allowed(const char *key, const char *const *allowed, int count) {
  for (int i = 0; i < count; i += 1) {
    if (strcmp(allowed[i], key) == 0) return true;
  }
  return false;
}

static bool ops_unknown_key(const FieldMap *fields, const char *const *allowed, int count) {
  for (int i = 0; i < fields->n; i += 1) {
    if (!ops_key_allowed(fields->items[i].key, allowed, count)) return true;
  }
  return false;
}

static void ops_alert(Out *out, const Article *a) {
  int64_t heat = dom_heat(a);
  if (heat >= ALERT_THRESHOLD) {
    out_add(out, "ALERT HOT %s %" PRId64, a->hid, heat);
  }
}

void ops_register(Registry *reg, Journal *journal, const FieldMap *fields, Out *out) {
  if (ops_unknown_key(fields, REG_KEYS, 5)) {
    ops_error(out, ST_BAD_ARG);
    return;
  }
  if (lex_require(fields, REG_KEYS, 5) != ST_OK) {
    ops_error(out, ST_SYNTAX);
    return;
  }
  char cat[MAX_CAT];
  if (lex_category(fld_get(fields, "cat"), cat, sizeof(cat)) != ST_OK) {
    ops_error(out, ST_BAD_ARG);
    return;
  }
  int64_t sent = 0;
  if (lex_bounded(fld_get(fields, "sent"), -100, 100, &sent) != ST_OK) {
    ops_error(out, ST_BAD_ARG);
    return;
  }
  int64_t reads = 0;
  if (lex_bounded(fld_get(fields, "reads"), 0, 1000000, &reads) != ST_OK) {
    ops_error(out, ST_BAD_ARG);
    return;
  }
  int64_t shares = 0;
  if (lex_bounded(fld_get(fields, "shares"), 0, 1000000, &shares) != ST_OK) {
    ops_error(out, ST_BAD_ARG);
    return;
  }
  Article article;
  if (dom_build(fld_get(fields, "id"), cat, sent, reads, shares, &article) != ST_OK) {
    ops_error(out, ST_BAD_ARG);
    return;
  }
  if (!reg_add(reg, &article)) {
    ops_error(out, ST_DUP_ID);
    return;
  }
  jrn_record_register(journal, &article);
  out_add(out, "OK REGISTERED %s heat=%" PRId64, article.hid, dom_heat(&article));
  ops_alert(out, &article);
}

void ops_update(Registry *reg, Journal *journal, const FieldMap *fields, Out *out) {
  if (ops_unknown_key(fields, REG_KEYS, 5)) {
    ops_error(out, ST_BAD_ARG);
    return;
  }
  if (!fld_has(fields, "id")) {
    ops_error(out, ST_SYNTAX);
    return;
  }
  Article *found = reg_find(reg, fld_get(fields, "id"));
  if (found == NULL) {
    ops_error(out, ST_NOT_FOUND);
    return;
  }
  Article next = *found;
  if (fld_has(fields, "cat")) {
    char cat[MAX_CAT];
    if (lex_category(fld_get(fields, "cat"), cat, sizeof(cat)) != ST_OK) {
      ops_error(out, ST_BAD_ARG);
      return;
    }
    snprintf(next.cat, MAX_CAT, "%s", cat);
  }
  if (fld_has(fields, "sent")) {
    int64_t sent = 0;
    if (lex_bounded(fld_get(fields, "sent"), -100, 100, &sent) != ST_OK) {
      ops_error(out, ST_BAD_ARG);
      return;
    }
    next.sent = sent;
  }
  if (fld_has(fields, "reads")) {
    int64_t reads = 0;
    if (lex_bounded(fld_get(fields, "reads"), 0, 1000000, &reads) != ST_OK) {
      ops_error(out, ST_BAD_ARG);
      return;
    }
    next.reads = reads;
  }
  if (fld_has(fields, "shares")) {
    int64_t shares = 0;
    if (lex_bounded(fld_get(fields, "shares"), 0, 1000000, &shares) != ST_OK) {
      ops_error(out, ST_BAD_ARG);
      return;
    }
    next.shares = shares;
  }
  if (!dom_valid_bounds(next.sent, next.reads, next.shares)) {
    ops_error(out, ST_BAD_ARG);
    return;
  }
  Article before = *found;
  *found = next;
  jrn_record_update(journal, found, &before);
  out_add(out, "OK UPDATED %s heat=%" PRId64, found->hid, dom_heat(found));
  ops_alert(out, found);
}

void ops_remove(Registry *reg, Journal *journal, const FieldMap *fields, Out *out) {
  if (ops_unknown_key(fields, REMOVE_KEYS, 1)) {
    ops_error(out, ST_BAD_ARG);
    return;
  }
  if (!fld_has(fields, "id")) {
    ops_error(out, ST_SYNTAX);
    return;
  }
  const Article *found = reg_find_const(reg, fld_get(fields, "id"));
  if (found == NULL) {
    ops_error(out, ST_NOT_FOUND);
    return;
  }
  Article snapshot = *found;
  reg_remove(reg, snapshot.hid);
  jrn_record_remove(journal, &snapshot);
  out_add(out, "OK REMOVED %s", snapshot.hid);
}

static void ops_undo(Registry *reg, const JournalEntry *entry) {
  if (strcmp(entry->kind, "reg") == 0) {
    reg_remove(reg, entry->hid);
    return;
  }
  if (strcmp(entry->kind, "upd") == 0) {
    Article *found = reg_find(reg, entry->hid);
    if (found != NULL && entry->has_before) *found = entry->before;
    return;
  }
  if (strcmp(entry->kind, "rem") == 0) {
    if (!reg_contains(reg, entry->hid) && entry->has_before) {
      reg_force_add(reg, &entry->before);
    }
  }
}

void ops_rollback(Registry *reg, Journal *journal, const FieldMap *fields, Out *out) {
  if (ops_unknown_key(fields, ROLLBACK_KEYS, 1)) {
    ops_error(out, ST_BAD_ARG);
    return;
  }
  int64_t n = 1;
  if (fld_has(fields, "n")) {
    if (lex_bounded(fld_get(fields, "n"), 1, JOURNAL_CAP, &n) != ST_OK) {
      ops_error(out, ST_BAD_ARG);
      return;
    }
  }
  StatusCode hint = jrn_replay_hint(journal, n);
  if (hint != ST_OK) {
    ops_error(out, hint);
    return;
  }
  int64_t applied = 0;
  while (applied < n) {
    JournalEntry entry;
    if (!jrn_pop(journal, &entry)) break;
    ops_undo(reg, &entry);
    applied += 1;
  }
  out_add(out, "OK ROLLBACK %" PRId64 " depth=%d", applied, jrn_depth(journal));
}
