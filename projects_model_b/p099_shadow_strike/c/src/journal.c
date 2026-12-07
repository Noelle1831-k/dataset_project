#include "common.h"

void jrn_init(Journal *journal)
{
    journal->count = 0;
}

int jrn_depth(const Journal *journal)
{
    return journal->count;
}

static void journal_append(Journal *journal, const JournalEntry *entry)
{
    if (journal->count >= JOURNAL_CAP) {
        memmove(&journal->entries[0], &journal->entries[1],
                (size_t)(JOURNAL_CAP - 1) * sizeof(JournalEntry));
        journal->count--;
    }
    journal->entries[journal->count] = *entry;
    journal->count++;
}

void jrn_record_deploy(Journal *journal, const char *kind, const char *id)
{
    JournalEntry entry;
    memset(&entry, 0, sizeof(entry));
    strncpy(entry.kind, kind, sizeof(entry.kind) - 1);
    strncpy(entry.first_id, id, MAX_ID);
    entry.target_active = true;
    entry.status = MISSION_ACTIVE;
    journal_append(journal, &entry);
}

void jrn_record_strike(Journal *journal, const Agent *agent,
                       const Target *target, const Mission *mission)
{
    JournalEntry entry;
    memset(&entry, 0, sizeof(entry));
    strncpy(entry.kind, "strike", sizeof(entry.kind) - 1);
    strncpy(entry.first_id, agent->agent_id, MAX_ID);
    strncpy(entry.second_id, target->target_id, MAX_ID);
    entry.score = agent->score;
    entry.strikes = agent->strikes;
    entry.detections = agent->detections;
    entry.target_active = target->active;
    entry.alert = mission->alert;
    entry.turn = mission->turn;
    entry.status = mission->status;
    entry.silent_hits = mission->silent_hits;
    journal_append(journal, &entry);
}

const char *jrn_rollback(Journal *journal, int steps, Registry *registry,
                         Mission *mission, int *reverted)
{
    *reverted = 0;
    if (steps < 1) {
        return "RANGE";
    }
    if (journal->count == 0) {
        return "EMPTY";
    }
    if (steps > journal->count) {
        return "LIMIT";
    }
    while (*reverted < steps) {
        JournalEntry entry = journal->entries[journal->count - 1];
        journal->count--;
        if (strcmp(entry.kind, "agent") == 0) {
            reg_remove_agent(registry, entry.first_id);
        } else if (strcmp(entry.kind, "target") == 0) {
            reg_remove_target(registry, entry.first_id);
        } else if (strcmp(entry.kind, "strike") == 0) {
            Agent *agent = reg_agent_mut(registry, entry.first_id);
            Target *target = reg_target_mut(registry, entry.second_id);
            if (agent != NULL && target != NULL) {
                agent->score = entry.score;
                agent->strikes = entry.strikes;
                agent->detections = entry.detections;
                target->active = entry.target_active;
                mission->alert = entry.alert;
                mission->turn = entry.turn;
                mission->status = entry.status;
                mission->silent_hits = entry.silent_hits;
            }
        }
        (*reverted)++;
    }
    return NULL;
}
