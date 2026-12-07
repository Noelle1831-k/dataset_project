#include "common.h"

static int compare_i64(const void *left, const void *right)
{
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

static void team_text(const QuestRow *row, char *out, size_t cap)
{
    int i;
    if (row->team_count == 0) {
        strcpy(out, "-");
        return;
    }
    out[0] = '\0';
    for (i = 0; i < row->team_count; i += 1) {
        if (i > 0) {
            strncat(out, ",", cap - strlen(out) - 1);
        }
        strncat(out, row->team[i], cap - strlen(out) - 1);
    }
}

void met_add(TextBlock *block, const char *line)
{
    if (block->count >= MAX_TEXT_LINES) {
        return;
    }
    strncpy(block->lines[block->count], line, LINE_CAP - 1);
    block->lines[block->count][LINE_CAP - 1] = '\0';
    block->count += 1;
}

void met_summary(const Engine *engine, TextBlock *block)
{
    QuestRow rows[MAX_QUESTS];
    int64_t pcts[MAX_QUESTS];
    int count = reg_quest_rows(&engine->state, rows);
    StatusCounts counts = reg_status_counts(&engine->state);
    RoleCounts roles = reg_role_counts(&engine->state);
    int64_t total_pct = 0;
    int64_t completion;
    int64_t mean_pct;
    int64_t median_pct = 0;
    int64_t reward_total = 0;
    int64_t mean_reward;
    int64_t points_total = 0;
    char line[LINE_CAP];
    int i;
    for (i = 0; i < count; i += 1) {
        pcts[i] = rows[i].pct;
        if (strcmp(rows[i].status, "done") == 0) {
            reward_total += rows[i].reward;
        }
    }
    qsort(pcts, (size_t)count, sizeof(int64_t), compare_i64);
    for (i = 0; i < count; i += 1) {
        total_pct += pcts[i];
    }
    mean_pct = count == 0 ? 0 : total_pct / (int64_t)count;
    if (count > 0) {
        int middle = count / 2;
        if (count % 2 == 1) {
            median_pct = pcts[middle];
        } else {
            median_pct = (pcts[middle - 1] + pcts[middle]) / 2;
        }
    }
    completion = count == 0 ? 0 : counts.done * 10000 / (int64_t)count;
    mean_reward = counts.done == 0 ? 0 : reward_total / counts.done;
    for (i = 0; i < engine->state.member_count; i += 1) {
        points_total += engine->state.members[i].points;
    }
    snprintf(line, sizeof(line),
             "REPORT SUMMARY party=%s capacity=%d members=%d quests=%d active=%" PRId64
             " done=%" PRId64 " tick=%" PRId64,
             engine->state.party, engine->state.capacity, engine->state.member_count,
             count, counts.active, counts.done, engine->state.tick);
    met_add(block, line);
    snprintf(line, sizeof(line),
             "METRIC completion_bp=%" PRId64 " mean_progress_bp=%" PRId64
             " median_progress_bp=%" PRId64,
             completion, mean_pct, median_pct);
    met_add(block, line);
    snprintf(line, sizeof(line),
             "METRIC reward_total=%" PRId64 " mean_reward=%" PRId64
             " points_total=%" PRId64,
             reward_total, mean_reward, points_total);
    met_add(block, line);
    snprintf(line, sizeof(line),
             "METRIC roles tank=%" PRId64 " healer=%" PRId64 " dps=%" PRId64
             " support=%" PRId64 " journal=%d",
             roles.tank, roles.healer, roles.dps, roles.support,
             jrn_size(&engine->journal));
    met_add(block, line);
}

void met_quests(const QuestRow *rows, int count, TextBlock *block)
{
    char line[LINE_CAP];
    char team[LINE_CAP];
    int i;
    snprintf(line, sizeof(line), "REPORT QUESTS count=%d", count);
    met_add(block, line);
    for (i = 0; i < count; i += 1) {
        team_text(&rows[i], team, sizeof(team));
        snprintf(line, sizeof(line),
                 "QUEST id=%s status=%s difficulty=%d progress=%" PRId64 "/%" PRId64
                 " pct=%" PRId64 " team=%s reward=%" PRId64,
                 rows[i].id, rows[i].status, rows[i].difficulty, rows[i].progress,
                 rows[i].required, rows[i].pct, team, rows[i].reward);
        met_add(block, line);
    }
}

void met_members(const MemberRow *rows, int count, TextBlock *block)
{
    char line[LINE_CAP];
    int i;
    snprintf(line, sizeof(line), "REPORT MEMBERS count=%d", count);
    met_add(block, line);
    for (i = 0; i < count; i += 1) {
        snprintf(line, sizeof(line),
                 "MEMBER id=%s name=%s role=%s slot=%d points=%" PRId64
                 " completed=%" PRId64 " active=%" PRId64,
                 rows[i].id, rows[i].name, rows[i].role, rows[i].slot,
                 rows[i].points, rows[i].completed, rows[i].active);
        met_add(block, line);
    }
}

void met_quest_detail(const QuestRow *row, TextBlock *block)
{
    char line[LINE_CAP];
    char team[LINE_CAP];
    team_text(row, team, sizeof(team));
    snprintf(line, sizeof(line),
             "REPORT QUEST id=%s title=%s status=%s difficulty=%d reward=%" PRId64
             " progress=%" PRId64 "/%" PRId64 " pct=%" PRId64 " team=%s",
             row->id, row->title, row->status, row->difficulty, row->reward,
             row->progress, row->required, row->pct, team);
    met_add(block, line);
}

void met_history(const JournalEntry *rows, int count, TextBlock *block)
{
    char line[LINE_CAP];
    int i;
    snprintf(line, sizeof(line), "REPORT HISTORY count=%d", count);
    met_add(block, line);
    for (i = 0; i < count; i += 1) {
        snprintf(line, sizeof(line), "JOURNAL seq=%d tick=%" PRId64 " command=%s note=%s",
                 rows[i].seq, rows[i].tick, rows[i].command, rows[i].note);
        met_add(block, line);
    }
}
