#include "common.h"

static const char *const LIST_SORTS[] = {
    "id", "level", "tax", "capacity", "jobs", "district"
};
static const char *const RANK_SORTS[] = {"score", "capacity", "jobs", "tax"};
static const char *sort_key = "id";
static int sort_direction = 1;

static int sign_of(int64_t value) {
    return (value > 0) - (value < 0);
}

static int64_t row_value(const Building *building, const char *key) {
    if (strcmp(key, "level") == 0) return building->level;
    if (strcmp(key, "tax") == 0) return dom_tax(building);
    if (strcmp(key, "capacity") == 0) return dom_capacity(building);
    return dom_jobs(building);
}

static int compare_rows(const void *left, const void *right) {
    const Building *a = (const Building *)left;
    const Building *b = (const Building *)right;
    int primary;
    if (strcmp(sort_key, "id") == 0) {
        primary = sign_of((int64_t)strcmp(a->ident, b->ident));
    } else if (strcmp(sort_key, "district") == 0) {
        primary = sign_of((int64_t)strcmp(a->district, b->district));
    } else {
        primary = sign_of(row_value(a, sort_key) - row_value(b, sort_key));
    }
    if (primary != 0) return primary * sort_direction;
    if (strcmp(sort_key, "id") == 0) return 0;
    return sign_of((int64_t)strcmp(a->ident, b->ident));
}

static int compare_rank(const void *left, const void *right) {
    const DistrictRow *a = (const DistrictRow *)left;
    const DistrictRow *b = (const DistrictRow *)right;
    int64_t value_a = strcmp(sort_key, "capacity") == 0 ? a->capacity :
                      strcmp(sort_key, "jobs") == 0 ? a->jobs :
                      strcmp(sort_key, "tax") == 0 ? a->tax : a->score;
    int64_t value_b = strcmp(sort_key, "capacity") == 0 ? b->capacity :
                      strcmp(sort_key, "jobs") == 0 ? b->jobs :
                      strcmp(sort_key, "tax") == 0 ? b->tax : b->score;
    int primary = sign_of(value_a - value_b);
    if (primary != 0) return primary * sort_direction;
    return sign_of((int64_t)strcmp(a->district, b->district));
}

void srch_collect_districts(const Registry *registry, DistrictRow *rows,
                            int *count) {
    Building lots[CITY_MAX_BUILDINGS];
    int building_count = 0;
    reg_ordered(registry, lots, &building_count);
    *count = 0;
    for (int index = 0; index < building_count; ++index) {
        const Building *building = &lots[index];
        int at = -1;
        for (int scan = 0; scan < *count; ++scan) {
            if (strcmp(rows[scan].district, building->district) == 0) {
                at = scan;
                break;
            }
        }
        if (at < 0) {
            at = *count;
            DistrictRow *row = &rows[*count];
            memset(row, 0, sizeof(*row));
            snprintf(row->district, sizeof(row->district), "%s", building->district);
            *count += 1;
        }
        DistrictRow *row = &rows[at];
        row->buildings += 1;
        row->capacity += dom_capacity(building);
        row->jobs += dom_jobs(building);
        row->tax += dom_tax(building);
        row->upkeep += dom_upkeep(building);
    }
    for (int index = 0; index < *count; ++index) {
        rows[index].score = met_district_score(&rows[index]);
    }
}

static StatusCode srch_query_list(const Registry *registry,
                                  const ParsedRequest *request,
                                  LineBuffer *output) {
    bool has_kind = lex_has_field(request, "kind");
    Kind kind = KIND_RES;
    if (has_kind) {
        char kind_text[CITY_MAX_ID];
        StatusCode status = lex_parse_ident(request, "kind", true, kind_text,
                                            sizeof(kind_text));
        if (status != ST_OK) return status;
        status = dom_parse_kind(kind_text, &kind);
        if (status != ST_OK) return status;
    }
    char district[CITY_MAX_ID];
    StatusCode status = lex_parse_ident(request, "district", false, district,
                                        sizeof(district));
    if (status != ST_OK) return status;
    for (size_t index = 0; district[index] != '\0'; ++index) {
        district[index] = (char)tolower((unsigned char)district[index]);
    }
    char sort[CITY_MAX_ID];
    status = lex_parse_choice(request, "sort", LIST_SORTS, 6, "id", ST_SORT,
                              sort, sizeof(sort));
    if (status != ST_OK) return status;
    char order[8];
    status = lex_parse_choice(request, "order", (const char *const[]){"asc", "desc"},
                              2, "asc", ST_MODE, order, sizeof(order));
    if (status != ST_OK) return status;
    int64_t limit_value = 0;
    status = lex_parse_int(request, "limit", 20, 1, 50, &limit_value);
    if (status != ST_OK) return status;
    int limit = (int)limit_value;
    Building all[CITY_MAX_BUILDINGS];
    Building rows[CITY_MAX_BUILDINGS];
    int total = 0;
    int filtered = 0;
    reg_ordered(registry, all, &total);
    for (int index = 0; index < total; ++index) {
        if (has_kind && all[index].kind != kind) continue;
        if (district[0] != '\0' && strcmp(all[index].district, district) != 0) {
            continue;
        }
        rows[filtered++] = all[index];
    }
    sort_key = sort;
    sort_direction = strcmp(order, "desc") == 0 ? -1 : 1;
    qsort(rows, (size_t)filtered, sizeof(Building), compare_rows);
    int shown = filtered < limit ? filtered : limit;
    char line[CITY_LINE_CAP];
    for (int index = 0; index < shown; ++index) {
        met_render_row(&rows[index], line, sizeof(line));
        lb_add(output, line);
    }
    snprintf(line, sizeof(line), "COUNT matched=%d shown=%d", filtered, shown);
    lb_add(output, line);
    return ST_OK;
}

static StatusCode srch_query_rank(const Registry *registry,
                                  const ParsedRequest *request,
                                  LineBuffer *output) {
    char sort[CITY_MAX_ID];
    StatusCode status = lex_parse_choice(request, "sort", RANK_SORTS, 4, "score",
                                         ST_SORT, sort, sizeof(sort));
    if (status != ST_OK) return status;
    char order[8];
    status = lex_parse_choice(request, "order", (const char *const[]){"asc", "desc"},
                              2, "desc", ST_MODE, order, sizeof(order));
    if (status != ST_OK) return status;
    int64_t limit_value = 0;
    status = lex_parse_int(request, "limit", 10, 1, 50, &limit_value);
    if (status != ST_OK) return status;
    int limit = (int)limit_value;
    DistrictRow rows[CITY_MAX_BUILDINGS];
    int total = 0;
    srch_collect_districts(registry, rows, &total);
    sort_key = sort;
    sort_direction = strcmp(order, "desc") == 0 ? -1 : 1;
    qsort(rows, (size_t)total, sizeof(DistrictRow), compare_rank);
    int shown = total < limit ? total : limit;
    char line[CITY_LINE_CAP];
    for (int index = 0; index < shown; ++index) {
        met_render_rank(index + 1, &rows[index], line, sizeof(line));
        lb_add(output, line);
    }
    snprintf(line, sizeof(line), "COUNT districts=%d shown=%d", total, shown);
    lb_add(output, line);
    return ST_OK;
}

StatusCode srch_run_query(const Registry *registry,
                          const ParsedRequest *request, LineBuffer *output) {
    if (!reg_active(registry)) return ST_STATE;
    char mode[16];
    StatusCode status = lex_parse_choice(request, "mode",
                                         (const char *const[]){"summary", "list", "rank"},
                                         3, "summary", ST_MODE, mode, sizeof(mode));
    if (status != ST_OK) return status;
    if (strcmp(mode, "summary") == 0) {
        const char *keys[] = {"kind", "district", "sort", "order", "limit"};
        for (int index = 0; index < 5; ++index) {
            if (lex_has_field(request, keys[index])) return ST_SYNTAX;
        }
        return met_render_summary(registry, output);
    }
    if (strcmp(mode, "list") == 0) return srch_query_list(registry, request, output);
    return srch_query_rank(registry, request, output);
}
