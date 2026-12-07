#include "common.h"

static const char *const kCreateKeys[] = {"id", "kind", "style", "words",
                                          "tables", "images"};
static const char *const kUpdateKeys[] = {"id", "field", "value"};
static const char *const kRemoveKeys[] = {"id"};
static const char *const kRollbackKeys[] = {"steps"};

static void ops_set_text(char *target, size_t cap, const char *source) {
  snprintf(target, cap, "%s", source);
}

static StatusCode ops_create(Registry *reg, Journal *journal, TokenList *args) {
  PairList pairs;
  Document doc;
  char id[DOC_ID_CAP];
  const char *kind = NULL;
  const char *style = NULL;
  int64_t words = 0;
  int64_t tables = 0;
  int64_t images = 0;
  char *snapshot = NULL;
  if (lex_pairs(args, &pairs, kCreateKeys, 6) != ST_OK ||
      lex_exact(&pairs, kCreateKeys, 6) != ST_OK) {
    return ST_SYNTAX;
  }
  if (lex_id(lex_get(&pairs, "id"), id, sizeof(id)) != ST_OK) {
    return ST_BAD_ARG;
  }
  kind = lex_get(&pairs, "kind");
  style = lex_get(&pairs, "style");
  if (!dom_kind_ok(kind) || !dom_style_ok(style)) {
    return ST_BAD_ARG;
  }
  if (lex_int(lex_get(&pairs, "words"), 0, 100000, &words) != ST_OK ||
      lex_int(lex_get(&pairs, "tables"), 0, 1000, &tables) != ST_OK ||
      lex_int(lex_get(&pairs, "images"), 0, 1000, &images) != ST_OK) {
    return ST_BAD_ARG;
  }
  if (reg_has(reg, id)) {
    return ST_EXISTS;
  }
  snapshot = dom_encode(reg);
  jrn_record(journal, snapshot);
  memset(&doc, 0, sizeof(doc));
  ops_set_text(doc.id, sizeof(doc.id), id);
  ops_set_text(doc.kind, sizeof(doc.kind), kind);
  ops_set_text(doc.style, sizeof(doc.style), style);
  doc.words = words;
  doc.tables = tables;
  doc.images = images;
  doc.created = reg_bump(reg);
  doc.updated = doc.created;
  reg_put(reg, &doc);
  printf("OK created id=%s score=%" PRId64 "\n", doc.id, dom_score(&doc));
  if (dom_alert(&doc)) {
    printf("ALERT high_complexity\n");
  }
  return ST_OK;
}

static StatusCode ops_update(Registry *reg, Journal *journal, TokenList *args) {
  PairList pairs;
  char id[DOC_ID_CAP];
  char rendered[32];
  const char *field = NULL;
  const char *raw = NULL;
  const Document *found = NULL;
  Document doc;
  char *snapshot = NULL;
  if (lex_pairs(args, &pairs, kUpdateKeys, 3) != ST_OK ||
      lex_exact(&pairs, kUpdateKeys, 3) != ST_OK) {
    return ST_SYNTAX;
  }
  if (lex_id(lex_get(&pairs, "id"), id, sizeof(id)) != ST_OK) {
    return ST_BAD_ARG;
  }
  field = lex_get(&pairs, "field");
  raw = lex_get(&pairs, "value");
  if (strcmp(field, "words") != 0 && strcmp(field, "tables") != 0 &&
      strcmp(field, "images") != 0 && strcmp(field, "style") != 0) {
    return ST_BAD_ARG;
  }
  found = reg_get(reg, id);
  if (found == NULL) {
    return ST_NOT_FOUND;
  }
  doc = *found;
  if (strcmp(field, "style") == 0) {
    if (!dom_style_ok(raw)) {
      return ST_BAD_ARG;
    }
    ops_set_text(doc.style, sizeof(doc.style), raw);
    ops_set_text(rendered, sizeof(rendered), raw);
  } else if (strcmp(field, "words") == 0) {
    if (lex_int(raw, 0, 100000, &doc.words) != ST_OK) {
      return ST_BAD_ARG;
    }
    snprintf(rendered, sizeof(rendered), "%" PRId64, doc.words);
  } else if (strcmp(field, "tables") == 0) {
    if (lex_int(raw, 0, 1000, &doc.tables) != ST_OK) {
      return ST_BAD_ARG;
    }
    snprintf(rendered, sizeof(rendered), "%" PRId64, doc.tables);
  } else if (strcmp(field, "images") == 0) {
    if (lex_int(raw, 0, 1000, &doc.images) != ST_OK) {
      return ST_BAD_ARG;
    }
    snprintf(rendered, sizeof(rendered), "%" PRId64, doc.images);
  } else {
    return ST_BAD_ARG;
  }
  snapshot = dom_encode(reg);
  jrn_record(journal, snapshot);
  doc.updated = reg_bump(reg);
  reg_put(reg, &doc);
  printf("OK updated id=%s %s=%s score=%" PRId64 "\n", doc.id, field, rendered,
         dom_score(&doc));
  if (dom_alert(&doc)) {
    printf("ALERT high_complexity\n");
  }
  return ST_OK;
}

static StatusCode ops_remove(Registry *reg, Journal *journal, TokenList *args) {
  PairList pairs;
  char id[DOC_ID_CAP];
  char *snapshot = NULL;
  if (lex_pairs(args, &pairs, kRemoveKeys, 1) != ST_OK ||
      lex_exact(&pairs, kRemoveKeys, 1) != ST_OK) {
    return ST_SYNTAX;
  }
  if (lex_id(lex_get(&pairs, "id"), id, sizeof(id)) != ST_OK) {
    return ST_BAD_ARG;
  }
  if (!reg_has(reg, id)) {
    return ST_NOT_FOUND;
  }
  snapshot = dom_encode(reg);
  jrn_record(journal, snapshot);
  reg_bump(reg);
  reg_remove(reg, id);
  printf("OK removed id=%s\n", id);
  return ST_OK;
}

static StatusCode ops_rollback(Registry *reg, Journal *journal, TokenList *args) {
  PairList pairs;
  Registry restored;
  int steps = 0;
  int available = 0;
  int applied = 0;
  if (lex_pairs(args, &pairs, kRollbackKeys, 1) != ST_OK ||
      lex_exact(&pairs, kRollbackKeys, 1) != ST_OK) {
    return ST_SYNTAX;
  }
  {
    int64_t parsed = 0;
    if (lex_int(lex_get(&pairs, "steps"), 1, 100, &parsed) != ST_OK) {
      return ST_BAD_ARG;
    }
    steps = (int)parsed;
  }
  available = jrn_depth(journal);
  if (available == 0) {
    return ST_EMPTY;
  }
  reg_init(&restored);
  if (jrn_replay(journal, steps, &restored) != ST_OK) {
    return ST_BAD_ARG;
  }
  applied = steps < available ? steps : available;
  *reg = restored;
  printf("OK rollback applied=%d version=%" PRId64 "\n", applied,
         reg->version);
  return ST_OK;
}

StatusCode ops_dispatch(const char *command, Registry *reg, Journal *journal,
                        TokenList *args) {
  if (strcmp(command, "CREATE") == 0) {
    return ops_create(reg, journal, args);
  }
  if (strcmp(command, "UPDATE") == 0) {
    return ops_update(reg, journal, args);
  }
  if (strcmp(command, "REMOVE") == 0) {
    return ops_remove(reg, journal, args);
  }
  return ops_rollback(reg, journal, args);
}
