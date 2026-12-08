#include "common.h"

/* Stateful domain operations, policy rules and rollback handling. */

StatusCode ops_register(Registry *reg, Journal *journal, const Fields *fields,
                        Out *out, Err *err) {
  /* Validate a new record and reject identifiers already in use. */
  Filter record;
  (void)journal;
  if (dom_build(fields, &record, err) != ST_OK) {
    return ST_BAD_ARG;
  }
  if (reg_find(reg, record.id) >= 0) {
    *err = "DUP_ID";
    return ST_BAD_ARG;
  }
  if (reg_insert(reg, &record, err) != ST_OK) {
    return ST_BAD_ARG;
  }
  out_add(out, "OK REGISTERED %s %s %" PRId64, record.id, record.style,
          record.rating);
  return ST_OK;
}

StatusCode ops_update(Registry *reg, Journal *journal, const Fields *fields,
                      Out *out, Err *err) {
  /* Apply selected field mutations behind a pre-image snapshot. */
  int index = reg_find(reg, fld_get(fields, "id", ""));
  Filter draft;
  int64_t number = 0;
  if (index < 0) {
    *err = "NOT_FOUND";
    return ST_NOT_FOUND;
  }
  if (!fld_has(fields, "rating") && !fld_has(fields, "style") &&
      !fld_has(fields, "category") && !fld_has(fields, "tags") &&
      !fld_has(fields, "uses")) {
    *err = "NO_FIELDS";
    return ST_BAD_ARG;
  }
  dom_clone(&reg->items[index], &draft);
  if (fld_has(fields, "rating")) {
    if (dom_rating(fld_get(fields, "rating", ""), &number, err) != ST_OK) {
      return ST_BAD_ARG;
    }
    draft.rating = number;
  }
  if (fld_has(fields, "style")) {
    char style[STYLE_LEN];
    if (lex_style(fld_get(fields, "style", ""), style, STYLE_LEN, err) != ST_OK) {
      return ST_BAD_ARG;
    }
    snprintf(draft.style, STYLE_LEN, "%s", style);
  }
  if (fld_has(fields, "category")) {
    char group[TEXT_LEN];
    if (lex_text(fld_get(fields, "category", "-"), true, group, TEXT_LEN, err) !=
        ST_OK) {
      return ST_BAD_ARG;
    }
    snprintf(draft.category, TEXT_LEN, "%s", group);
  }
  if (fld_has(fields, "tags")) {
    char tags[MAX_TAGS][TAG_LEN];
    int count = 0;
    int t;
    if (lex_tags(fld_get(fields, "tags", "-"), tags, &count, err) != ST_OK) {
      return ST_BAD_ARG;
    }
    for (t = 0; t < count; t++) {
      snprintf(draft.tags[t], TAG_LEN, "%s", tags[t]);
    }
    draft.tag_count = count;
  }
  if (fld_has(fields, "uses")) {
    if (dom_uses(fld_get(fields, "uses", "0"), &number, err) != ST_OK) {
      return ST_BAD_ARG;
    }
    draft.uses = number;
  }
  jrn_record(journal, reg->items[index].id, &reg->items[index]);
  dom_clone(&draft, &reg->items[index]);
  out_add(out, "OK UPDATED %s %" PRId64 " %" PRId64, draft.id, draft.rating,
          draft.uses);
  return ST_OK;
}

StatusCode ops_remove(Registry *reg, Journal *journal, const Fields *fields,
                      Out *out, Err *err) {
  /* Delete a record while preserving its pre-image for rollback. */
  int index = reg_find(reg, fld_get(fields, "id", ""));
  Filter snapshot;
  if (index < 0) {
    *err = "NOT_FOUND";
    return ST_NOT_FOUND;
  }
  dom_clone(&reg->items[index], &snapshot);
  jrn_record(journal, snapshot.id, &snapshot);
  reg_remove(reg, snapshot.id);
  out_add(out, "OK REMOVED %s %d", snapshot.id, reg->count);
  return ST_OK;
}

StatusCode ops_rollback(Registry *reg, Journal *journal, const Fields *fields,
                        Out *out, Err *err) {
  /* Replay the journal backwards by a bounded number of steps. */
  const char *raw = fld_get(fields, "steps", "");
  int64_t steps = 0;
  int applied = 0;
  size_t k;
  if (raw[0] == '\0') {
    *err = "BAD_STEPS";
    return ST_BAD_ARG;
  }
  for (k = 0; raw[k] != '\0'; k++) {
    if (!isdigit((unsigned char)raw[k])) {
      *err = "BAD_STEPS";
      return ST_BAD_ARG;
    }
    if (steps <= 100000) {
      steps = steps * 10 + (raw[k] - '0');
    }
  }
  if (steps > 100000) {
    *err = "BAD_STEPS";
    return ST_BAD_ARG;
  }
  applied = jrn_replay(journal, reg, steps);
  out_add(out, "OK ROLLED_BACK %d %d", applied, journal->count);
  return ST_OK;
}

StatusCode ops_alerts(const Registry *reg, Out *out) {
  /* Policy alert roll-up across the live collection. */
  int cold = 0;
  int hot = 0;
  int i;
  for (i = 0; i < reg->count; i++) {
    if (reg->items[i].rating < 60) {
      cold++;
    } else if (reg->items[i].uses >= 500) {
      hot++;
    }
  }
  out_add(out, "ALERTS %d %d", cold, hot);
  return ST_OK;
}
