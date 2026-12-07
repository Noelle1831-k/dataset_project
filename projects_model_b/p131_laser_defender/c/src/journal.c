#include "common.h"

void jrn_push(Journal *journal, const State *state) {
 if (journal->count >= MAX_SNAPSHOTS) { for (int i = 1; i < journal->count; ++i) journal->snapshots[i - 1] = journal->snapshots[i]; --journal->count; }
 journal->snapshots[journal->count++] = *state;
}

int jrn_rollback(Journal *journal, State *state, int count) {
 if (journal->count == 0) return 0; int actual = count < journal->count ? count : journal->count;
 for (int i = 0; i < actual; ++i) *state = journal->snapshots[--journal->count];
 ++state->undo_ops; char note[LINE_LEN]; snprintf(note, LINE_LEN, "UNDO steps=%d", actual); jrn_note(journal, note);
 return actual;
}

void jrn_note(Journal *journal, const char *text) {
 if (journal->note_count >= MAX_NOTES) { for (int i = 1; i < journal->note_count; ++i) snprintf(journal->notes[i - 1], LINE_LEN, "%s", journal->notes[i]); --journal->note_count; }
 snprintf(journal->notes[journal->note_count++], LINE_LEN, "%s", text);
}

void jrn_recent(Journal *journal, Result *result, int limit) {
 result->ok = true; result->count = 0; if (journal->note_count == 0) { snprintf(result->lines[result->count++], LINE_LEN, "LOG entries=0"); return; }
 int start = journal->note_count - limit; if (start < 0) start = 0;
 for (int i = start; i < journal->note_count; ++i) snprintf(result->lines[result->count++], LINE_LEN, "LOG entry=%s", journal->notes[i]);
}
