#include "common.h"

ErrCode dom_build_expense(const char *id, const char *category, int64_t amount,
                          Expense *out)
{
    if (id == NULL || id[0] == '\0' || category == NULL || category[0] == '\0' ||
        amount < 0) {
        return EC_BAD_ARG;
    }
    memset(out, 0, sizeof(*out));
    strcpy(out->id, id);
    strcpy(out->category, category);
    out->amount = amount;
    out->used = true;
    return EC_OK;
}

ErrCode dom_build_budget(const char *category, int64_t limit, Budget *out)
{
    if (category == NULL || category[0] == '\0' || limit < 0) {
        return EC_BAD_ARG;
    }
    memset(out, 0, sizeof(*out));
    strcpy(out->category, category);
    out->limit = limit;
    out->used = true;
    return EC_OK;
}

const char *dom_status_text(int64_t spend, int64_t limit)
{
    if (limit < 0) {
        return "UNBUDGETED";
    }
    if (spend < limit) {
        return "UNDER";
    }
    if (spend == limit) {
        return "EXACT";
    }
    return "OVER";
}

void dom_project_row(const char *category, int64_t spend, int64_t limit,
                     CategoryRow *row)
{
    memset(row, 0, sizeof(*row));
    strcpy(row->category, category);
    row->spend = spend;
    row->limit = limit;
    row->remaining = limit < 0 ? 0 : limit - spend;
    strcpy(row->status, dom_status_text(spend, limit));
}

int64_t dom_overrun(int64_t spend, int64_t limit)
{
    if (limit >= 0 && spend > limit) {
        return spend - limit;
    }
    return 0;
}
