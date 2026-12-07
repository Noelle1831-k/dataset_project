#include "common.h"

const char *const DOM_ACCOUNT_TYPES[4] = {
    "checking", "savings", "credit", "investment"
};
const char *const DOM_ENTRY_KINDS[2] = {"expense", "income"};
const char *const DOM_REMOVE_KINDS[3] = {"account", "entry", "goal"};
const char *const DOM_BOARD_METRICS[3] = {"spend", "util", "funded"};

void dom_make_account(Account *out, const char *id, const char *name, int type,
                      long long open_day)
{
    memset(out, 0, sizeof(*out));
    strncpy(out->id, id, DOM_NAME_MAX);
    strncpy(out->name, name, DOM_NAME_MAX);
    out->type = type;
    out->open_day = open_day;
}

void dom_make_budget(Budget *out, const char *cat, long long limit)
{
    memset(out, 0, sizeof(*out));
    strncpy(out->cat, cat, DOM_NAME_MAX);
    out->limit = limit;
}

void dom_make_entry(Entry *out, const char *id, const char *acct, int kind,
                    const char *cat, long long amt, long long day)
{
    memset(out, 0, sizeof(*out));
    strncpy(out->id, id, DOM_NAME_MAX);
    strncpy(out->acct, acct, DOM_NAME_MAX);
    strncpy(out->cat, cat, DOM_NAME_MAX);
    out->kind = kind;
    out->amt = amt;
    out->day = day;
}

void dom_make_goal(Goal *out, const char *id, const char *name, long long target,
                   long long by_day)
{
    memset(out, 0, sizeof(*out));
    strncpy(out->id, id, DOM_NAME_MAX);
    strncpy(out->name, name, DOM_NAME_MAX);
    out->target = target;
    out->by_day = by_day;
    out->funded = 0;
}

bool dom_goal_met(const Goal *goal)
{
    return goal->funded >= goal->target;
}

long long dom_util_bp(long long part, long long whole)
{
    if (whole <= 0) {
        return 0;
    }
    return part * 10000LL / whole;
}

long long dom_signed_bp(long long value, long long base)
{
    if (base <= 0) {
        return 0;
    }
    long long magnitude = (value < 0 ? -value : value) * 10000LL / base;
    return value < 0 ? -magnitude : magnitude;
}
