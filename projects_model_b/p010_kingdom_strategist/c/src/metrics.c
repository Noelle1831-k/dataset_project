#include "common.h"

void met_print_error(StatusCode status) {
    const char *code = "UNKNOWN";
    switch (status) {
        case STATUS_SYNTAX: code = "SYNTAX"; break;
        case STATUS_TERRAIN: code = "TERRAIN"; break;
        case STATUS_ID: code = "ID"; break;
        case STATUS_NAME: code = "NAME"; break;
        case STATUS_EXISTS: code = "EXISTS"; break;
        case STATUS_NOTFOUND: code = "NOTFOUND"; break;
        case STATUS_SECTOR: code = "SECTOR"; break;
        case STATUS_STATE: code = "STATE"; break;
        case STATUS_RESOURCE: code = "RESOURCE"; break;
        case STATUS_TROOPS: code = "TROOPS"; break;
        case STATUS_BAD_TARGET: code = "BAD_TARGET"; break;
        case STATUS_RANGE: code = "RANGE"; break;
        case STATUS_SORT: code = "SORT"; break;
        default: break;
    }
    printf("ERR %s\n", code);
}

int64_t met_floor_div(int64_t numerator, int64_t denominator) {
    int64_t quotient = numerator / denominator;
    const int64_t remainder = numerator % denominator;
    if (remainder != 0 && ((remainder < 0) != (denominator < 0))) {
        quotient -= 1;
    }
    return quotient;
}

int64_t met_mean_score(DomKingdom **rows, size_t count) {
    if (count == 0) {
        return 0;
    }
    int64_t total = 0;
    for (size_t index = 0; index < count; ++index) {
        total += dom_score(rows[index]);
    }
    return met_floor_div(total, (int64_t)count);
}

void met_print_status(const DomKingdom *kingdom) {
    printf("KINGDOM id=%s name=%s terrain=%s farm=%" PRId64 " mine=%" PRId64
           " barracks=%" PRId64 " walls=%" PRId64 " grain=%" PRId64
           " gold=%" PRId64 " troops=%" PRId64 " morale=%" PRId64
           " wins=%" PRId64 " losses=%" PRId64 " status=%s score=%" PRId64 "\n",
           kingdom->id, kingdom->name, dom_terrain_name(kingdom->terrain),
           kingdom->farm, kingdom->mine, kingdom->barracks, kingdom->walls,
           kingdom->grain, kingdom->gold, kingdom->troops, kingdom->morale,
           kingdom->wins, kingdom->losses, dom_status_name(kingdom->status),
           dom_score(kingdom));
}

void met_print_report(const RegContext *reg, SrchSort sort, int64_t limit) {
    DomKingdom **rows = NULL;
    const size_t total = srch_leaderboard(reg, sort, limit, &rows);
    const size_t shown = total < (size_t)limit ? total : (size_t)limit;
    const char *sort_name = sort == SRCH_SORT_TROOPS ? "troops"
                            : sort == SRCH_SORT_ID ? "id"
                                                   : "score";
    printf("REPORT count=%zu sort=%s limit=%" PRId64 " mean=%" PRId64 "\n", total,
           sort_name, limit, met_mean_score(rows, shown));
    for (size_t index = 0; index < shown; ++index) {
        printf("RANK rank=%zu id=%s score=%" PRId64 " troops=%" PRId64 "\n",
               index + 1, rows[index]->id, dom_score(rows[index]),
               rows[index]->troops);
    }
    free(rows);
}
