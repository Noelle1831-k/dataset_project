#include "common.h"

void reg_init(Registry *reg)
{
    memset(reg, 0, sizeof(*reg));
    reg->next_run = 1;
}

bool reg_level_known(const Registry *reg, const char *level_id)
{
    for (int i = 0; i < reg->nlevels; i += 1) {
        if (strcmp(reg->level_ids[i], level_id) == 0) {
            return true;
        }
    }
    return false;
}

RunState *reg_start(Registry *reg, const Level *level)
{
    if (!reg_level_known(reg, level->id) && reg->nlevels < REG_MAX_LEVELS) {
        strncpy(reg->level_ids[reg->nlevels], level->id, 16);
        reg->level_ids[reg->nlevels][16] = '\0';
        reg->nlevels += 1;
    }
    if (reg->has_current) {
        reg->abandoned += 1;
    }
    reg->starts += 1;
    dom_new_run(level, reg->next_run, &reg->current);
    reg->next_run += 1;
    reg->has_current = true;
    return &reg->current;
}

RunState *reg_current(Registry *reg)
{
    return reg->has_current ? &reg->current : NULL;
}

void reg_finalize(Registry *reg, RunState *run, int64_t score)
{
    if (run->finalized) {
        return;
    }
    run->finalized = true;
    if (run->status == DOM_CLEARED) {
        if (reg->nrecords < REG_MAX_RECORDS) {
            Record *row = &reg->records[reg->nrecords];
            memset(row, 0, sizeof(*row));
            row->run = run->run_id;
            strncpy(row->id, run->level.id, sizeof(row->id) - 1);
            row->score = score;
            row->ticks = run->ticks;
            row->moves = run->moves;
            for (int i = 0; i < DOM_MAX_CELLS; i += 1) {
                if (run->collected[i] != 0) {
                    row->stars += 1;
                }
            }
            reg->nrecords += 1;
        }
        reg->clears += 1;
    } else if (run->status == DOM_TRAPPED) {
        reg->traps += 1;
    }
}

void reg_revoke(Registry *reg, int run_id)
{
    int kept = 0;
    for (int i = 0; i < reg->nrecords; i += 1) {
        if (reg->records[i].run != run_id) {
            reg->records[kept] = reg->records[i];
            kept += 1;
        }
    }
    if (kept < reg->nrecords) {
        reg->nrecords = kept;
        reg->clears = reg->clears > 0 ? reg->clears - 1 : 0;
    }
}

int reg_record_count(const Registry *reg)
{
    return reg->nrecords;
}
