#include "common.h"

static void fail(Result *result, const char *text) { result->ok = false; snprintf(result->error, LINE_LEN, "%s", text); }
static void line(Result *result, const char *text) { result->ok = true; result->count = 0; snprintf(result->lines[result->count++], LINE_LEN, "%s", text); }
static void commit(State *state, Journal *journal, const State *held, Result *result) {
 (void)state;
 if (!result->ok) return; jrn_push(journal, held); for (int i = 0; i < result->count; ++i) jrn_note(journal, result->lines[i]); }

void app_dispatch(State *state, Journal *journal, char tokens[][TOKEN_LEN], int count, Result *result) {
 char cmd[TOKEN_LEN], error[LINE_LEN], word[TOKEN_LEN]; result->ok = true; result->count = 0; result->stop = false;
 snprintf(cmd, TOKEN_LEN, "%s", tokens[0]); for (size_t i = 0; cmd[i] != '\0'; ++i) cmd[i] = (char)toupper((unsigned char)cmd[i]);
 if (strcmp(cmd, "EXIT") == 0 || strcmp(cmd, "QUIT") == 0) { line(result, "BYE"); result->stop = true; return; }
 if (strcmp(cmd, "INIT") == 0) {
  if (lex_need(tokens, count, 3, "INIT <sector> <difficulty>", error)) { fail(result, error); return; }
  Decoded parsed; lex_int(tokens[2], 1, 5, "difficulty", &parsed);
  if (!lex_name(tokens[1])) { fail(result, "ERR SYNTAX sector invalid"); return; }
  if (!parsed.ok) { fail(result, parsed.error); return; }
  *state = dom_reset(tokens[1], parsed.value); memset(journal, 0, sizeof(Journal));
  snprintf(result->lines[0], LINE_LEN, "OK INIT sector=%s difficulty=%d hull=100 shield=0 tick=0", tokens[1], parsed.value); result->count = 1; return;
 }
 if (!dom_active(state)) { fail(result, "ERR STATE arena unavailable"); return; }
 if (strcmp(cmd, "SPAWN") == 0) {
  if (lex_need(tokens, count, 6, "SPAWN <id> <hp> <armor> <lane> <speed>", error)) { fail(result, error); return; }
  if (!lex_name(tokens[1])) { fail(result, "ERR SYNTAX id invalid"); return; }
  Decoded hp, armor, lane, speed; lex_int(tokens[2], 1, 200, "hp", &hp); lex_int(tokens[3], 0, 50, "armor", &armor);
  lex_int(tokens[4], 0, 7, "lane", &lane); lex_int(tokens[5], 1, 10, "speed", &speed);
  const char *first = !hp.ok ? hp.error : !armor.ok ? armor.error : !lane.ok ? lane.error : !speed.ok ? speed.error : NULL;
  if (first) { fail(result, first); return; } State held = *state; ops_spawn(state, tokens[1], hp.value, armor.value, lane.value, speed.value, result); commit(state, journal, &held, result); return;
 }
 if (strcmp(cmd, "FIRE") == 0) {
  if (lex_need(tokens, count, 4, "FIRE <id> <power> <FOCUS|SPREAD>", error)) { fail(result, error); return; }
  Decoded power; lex_int(tokens[2], 1, 20, "power", &power); if (!power.ok) { fail(result, power.error); return; }
  const char *modes[2] = {"FOCUS", "SPREAD"}; if (!lex_upper(tokens[3], modes, 2, word, error)) { fail(result, error); return; }
  State held = *state; ops_fire(state, tokens[1], power.value, strcmp(word, "FOCUS") == 0, result); commit(state, journal, &held, result); return;
 }
 if (strcmp(cmd, "SHIELD") == 0) {
  if (lex_need(tokens, count, 3, "SHIELD <RAISE|DEFLECT|RECHARGE> <amount>", error)) { fail(result, error); return; }
  const char *modes[3] = {"RAISE", "DEFLECT", "RECHARGE"}; Decoded amount;
  bool keyword = lex_upper(tokens[1], modes, 3, word, error); lex_int(tokens[2], 1, 50, "amount", &amount);
  if (!keyword) { fail(result, error); return; } if (!amount.ok) { fail(result, amount.error); return; }
  State held = *state; ops_shield(state, word, amount.value, result); commit(state, journal, &held, result); return;
 }
 if (strcmp(cmd, "TICK") == 0) {
  if (lex_need(tokens, count, 2, "TICK <n>", error)) { fail(result, error); return; }
  Decoded ticks; lex_int(tokens[1], 1, 50, "ticks", &ticks); if (!ticks.ok) { fail(result, ticks.error); return; }
  State held = *state; ops_tick(state, ticks.value, result); commit(state, journal, &held, result); return;
 }
 if (strcmp(cmd, "UNDO") == 0) {
  if (lex_need(tokens, count, 2, "UNDO <n>", error)) { fail(result, error); return; }
  Decoded steps; lex_int(tokens[1], 1, 20, "steps", &steps); if (!steps.ok) { fail(result, steps.error); return; }
  int before = state->undo_ops, actual = jrn_rollback(journal, state, steps.value); if (actual == 0) { fail(result, "ERR EMPTY no snapshots"); return; }
  state->undo_ops = before + 1; snprintf(result->lines[0], LINE_LEN, "OK UNDO steps=%d tick=%d score=%d", actual, state->tick, state->score); result->count = 1; return;
 }
 if (strcmp(cmd, "REPORT") == 0) {
  if (lex_need(tokens, count, 2, "REPORT <STATE|SCORE|STATS|LANES|LOG>", error)) { fail(result, error); return; }
  const char *reports[5] = {"STATE", "SCORE", "STATS", "LANES", "LOG"};
  if (!lex_upper(tokens[1], reports, 5, word, error)) { fail(result, error); return; }
  result->count = 0;
  if (strcmp(word, "STATE") == 0) met_state(state, result->lines[result->count++]);
  else if (strcmp(word, "SCORE") == 0) met_score(state, result->lines[result->count++]);
  else if (strcmp(word, "STATS") == 0) met_stats(state, result->lines[result->count++]);
  else if (strcmp(word, "LANES") == 0) met_lanes(state, result);
  else jrn_recent(journal, result, 4);
  return;
 }
 snprintf(error, LINE_LEN, "ERR SYNTAX unknown command %s", tokens[0]); fail(result, error);
}

int main(void) {
 State state; Journal journal; Result result; char input[1024]; char tokens[MAX_TOKENS][TOKEN_LEN];
 memset(&state, 0, sizeof(state)); memset(&journal, 0, sizeof(journal));
 while (fgets(input, sizeof(input), stdin) != NULL) {
  int count = lex_tokenize(input, tokens, MAX_TOKENS); if (count == 0) continue;
  app_dispatch(&state, &journal, tokens, count, &result);
  if (!result.ok) printf("%s\n", result.error); else for (int i = 0; i < result.count; ++i) printf("%s\n", result.lines[i]);
  if (result.stop) break;
 }
 return 0;
}
