#include "common.h"

void jrn_init(JrnJournal *journal)
{
  journal->count = 0;
  journal->pushes = 0;
  journal->replays = 0;
}

static JrnStack *jrn_find(JrnJournal *journal, const char *cid)
{
  for (int index = 0; index < journal->count; index++) {
    if (strcmp(journal->stacks[index].cid, cid) == 0) {
      return &journal->stacks[index];
    }
  }
  return NULL;
}

void jrn_record(JrnJournal *journal, const char *cid, const DomSnapshot *snap)
{
  JrnStack *stack = jrn_find(journal, cid);
  if (stack == NULL) {
    if (journal->count >= REG_MAX_ITEMS) {
      return;
    }
    stack = &journal->stacks[journal->count];
    memcpy(stack->cid, cid, strlen(cid) + 1);
    stack->depth = 0;
    journal->count++;
  }
  if (stack->depth < JRN_STACK_MAX) {
    stack->snaps[stack->depth] = *snap;
    stack->depth++;
  }
  journal->pushes++;
}

int jrn_replay(JrnJournal *journal, const char *cid, DomSnapshot *out)
{
  JrnStack *stack = jrn_find(journal, cid);
  if (stack == NULL || stack->depth <= 0) {
    return 0;
  }
  stack->depth--;
  *out = stack->snaps[stack->depth];
  journal->replays++;
  return 1;
}

int jrn_depth(const JrnJournal *journal, const char *cid)
{
  for (int index = 0; index < journal->count; index++) {
    if (strcmp(journal->stacks[index].cid, cid) == 0) {
      return journal->stacks[index].depth;
    }
  }
  return 0;
}
