#include "common.h"

static const char *DATASET_KEYS[] = {"id", "target", "k"};
static const char *ADD_KEYS[] = {"id", "row", "label"};
static const char *ID_KEYS[] = {"id"};
static const char *PREDICT_KEYS[] = {"id", "row"};

static void fail(StatusCode status) {
  printf("%s\n", dom_status_text(status));
}

static bool dispatch(char tokens[][MAX_TOKEN_LEN], int ntokens, OpsEngine *engine, bool *stop) {
  *stop = false;
  lex_upper(tokens[0]);
  if (strcmp(tokens[0], "EXIT") == 0 || strcmp(tokens[0], "QUIT") == 0) {
    *stop = true;
    return true;
  }
  LexPair pairs[MAX_TOKENS];
  int npairs = 0;
  if (!lex_split_pairs(tokens + 1, ntokens - 1, pairs, &npairs)) {
    fail(ST_SYNTAX);
    return true;
  }
  if (strcmp(tokens[0], "DATASET") == 0) {
    if (!lex_has_exact_keys(pairs, npairs, DATASET_KEYS, 3)) {
      fail(ST_SYNTAX);
      return true;
    }
    const char *ident = lex_value(pairs, npairs, "id");
    const char *target = lex_value(pairs, npairs, "target");
    int64_t k = 0;
    bool k_ok = lex_parse_int(lex_value(pairs, npairs, "k"), 1, 15, &k);
    if (!lex_valid_ident(ident, MAX_ID) || !lex_valid_ident(target, MAX_TARGET) || !k_ok) {
      fail(ST_BAD_ARG);
      return true;
    }
    ops_create(engine, ident, target, (int)k);
    return true;
  }
  if (strcmp(tokens[0], "ADD") == 0) {
    if (!lex_has_exact_keys(pairs, npairs, ADD_KEYS, 3)) {
      fail(ST_SYNTAX);
      return true;
    }
    int64_t feats[MAX_FEATURES];
    int nfeat = 0;
    bool row_ok = lex_parse_row(lex_value(pairs, npairs, "row"), feats, &nfeat);
    int64_t label = 0;
    bool label_ok = lex_parse_int(lex_value(pairs, npairs, "label"), -1000, 1000, &label);
    const char *ident = lex_value(pairs, npairs, "id");
    if (!lex_valid_ident(ident, MAX_ID)) {
      fail(ST_BAD_ARG);
      return true;
    }
    ops_add(engine, ident, row_ok, feats, nfeat, label_ok, label);
    return true;
  }
  if (strcmp(tokens[0], "TRAIN") == 0 || strcmp(tokens[0], "EVAL") == 0 ||
      strcmp(tokens[0], "UNDO") == 0) {
    if (!lex_has_exact_keys(pairs, npairs, ID_KEYS, 1)) {
      fail(ST_SYNTAX);
      return true;
    }
    const char *ident = lex_value(pairs, npairs, "id");
    if (!lex_valid_ident(ident, MAX_ID)) {
      fail(ST_BAD_ARG);
      return true;
    }
    if (strcmp(tokens[0], "TRAIN") == 0) ops_train(engine, ident);
    else if (strcmp(tokens[0], "EVAL") == 0) ops_evaluate(engine, ident);
    else ops_undo(engine, ident);
    return true;
  }
  if (strcmp(tokens[0], "PREDICT") == 0) {
    if (!lex_has_exact_keys(pairs, npairs, PREDICT_KEYS, 2)) {
      fail(ST_SYNTAX);
      return true;
    }
    int64_t feats[MAX_FEATURES];
    int nfeat = 0;
    bool row_ok = lex_parse_row(lex_value(pairs, npairs, "row"), feats, &nfeat);
    const char *ident = lex_value(pairs, npairs, "id");
    if (!lex_valid_ident(ident, MAX_ID)) {
      fail(ST_BAD_ARG);
      return true;
    }
    ops_predict(engine, ident, row_ok, feats, nfeat);
    return true;
  }
  if (strcmp(tokens[0], "REPORT") == 0) {
    if (npairs != 0) {
      fail(ST_SYNTAX);
      return true;
    }
    ops_report(engine);
    return true;
  }
  fail(ST_SYNTAX);
  return true;
}

int main(void) {
  static Registry registry;
  static JrnLog journal;
  static OpsEngine engine;
  static char tokens[MAX_TOKENS][MAX_TOKEN_LEN];
  reg_init(&registry);
  jrn_init(&journal);
  ops_init(&engine, &registry, &journal);

  char line[MAX_TOKENS * MAX_TOKEN_LEN];
  while (fgets(line, sizeof(line), stdin) != NULL) {
    int ntokens = lex_tokenize(line, tokens);
    if (ntokens == 0) continue;
    if (ntokens < 0) {
      fail(ST_SYNTAX);
      continue;
    }
    bool stop = false;
    dispatch(tokens, ntokens, &engine, &stop);
    if (stop) break;
  }
  return 0;
}
