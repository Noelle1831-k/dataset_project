#include "common.h"

Summary met_summarize(const BoardResult *board, int64_t total_resources, int64_t budget) {
    Summary summary;
    memset(&summary, 0, sizeof(summary));
    summary.count = board->shown;
    if (summary.count > 0) {
        int64_t total = 0;
        for (int index = 0; index < summary.count; index++) total += board->items[index].score;
        summary.mean = total / summary.count;
        summary.median = board->items[(summary.count - 1) / 2].score;
        summary.max_score = board->items[0].score;
    }
    if (budget > 0) summary.used = total_resources * 10000 / budget;
    return summary;
}

void met_print_header(int total, int shown, const Summary *summary) {
    printf("LEADERBOARD total=%d shown=%d mean=%" PRId64 " median=%" PRId64
           " max=%" PRId64 " used=%" PRId64 "\n",
           total, shown, summary->mean, summary->median, summary->max_score, summary->used);
}

void met_print_rows(const BoardResult *board, int64_t target) {
    for (int index = 0; index < board->shown; index++) {
        const Player *player = &board->items[index].player;
        Advice advice = dom_advise(player, target);
        printf("RANK rank=%d id=%s score=%" PRId64 " status=%s action=%s\n",
               index + 1, player->id, board->items[index].score,
               dom_status(player, target), advice.action);
    }
    printf("END\n");
}
