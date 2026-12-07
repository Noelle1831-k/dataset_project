#include "common.h"

void jrn_record(Context *context)
{
    if (context->history_count >= JOURNAL_LIMIT) {
        for (int index = 1; index < JOURNAL_LIMIT; ++index) {
            context->history[index - 1][0] = context->history[index][0];
            memcpy(context->history[index - 1], context->history[index],
                   sizeof(Loop) * (size_t)MAX_LOOPS);
            context->history_counts[index - 1] = context->history_counts[index];
        }
        context->history_count = JOURNAL_LIMIT - 1;
    }
    memcpy(context->history[context->history_count], context->loops,
           sizeof(Loop) * (size_t)context->count);
    context->history_counts[context->history_count] = context->count;
    context->history_count += 1;
}

StatusCode jrn_rollback(Context *context, int64_t count)
{
    if (count < 1 || count > context->history_count) {
        return ST_HISTORY;
    }
    for (int64_t index = 0; index < count; ++index) {
        context->history_count -= 1;
        reg_restore(context, context->history[context->history_count],
                    context->history_counts[context->history_count]);
    }
    printf("OK ROLLBACK n=%" PRId64 " depth=%d\n", count,
           context->history_count);
    return ST_OK;
}
