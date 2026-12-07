#include "common.h"

static const Profile PROFILES[3] = {
    {100, 50, 7, 3, 25, 0},
    {160, 80, 11, 5, 0, 14},
    {220, 110, 16, 7, 0, 18}
};

StatusCode dom_parse_kind(const char *text, Kind *kind) {
    char lowered[CITY_MAX_ID];
    size_t length = strlen(text);
    if (length == 0 || length >= sizeof(lowered)) return ST_KIND;
    for (size_t index = 0; index < length; ++index) {
        lowered[index] = (char)tolower((unsigned char)text[index]);
    }
    lowered[length] = '\0';
    if (strcmp(lowered, "res") == 0) *kind = KIND_RES;
    else if (strcmp(lowered, "com") == 0) *kind = KIND_COM;
    else if (strcmp(lowered, "ind") == 0) *kind = KIND_IND;
    else return ST_KIND;
    return ST_OK;
}

const char *dom_kind_name(Kind kind) {
    if (kind == KIND_RES) return "res";
    if (kind == KIND_COM) return "com";
    return "ind";
}

const Profile *dom_profile(Kind kind) {
    return &PROFILES[(int)kind];
}

void dom_new_state(int64_t budget, CityState *state) {
    memset(state, 0, sizeof(*state));
    state->active = true;
    state->tick = 0;
    state->treasury = budget;
    state->population = 0;
    state->happiness = 50;
}

StatusCode dom_make_building(const char *ident, const char *kind,
                             const char *district, Building *building) {
    Kind parsed;
    StatusCode status = dom_parse_kind(kind, &parsed);
    if (status != ST_OK) return status;
    memset(building, 0, sizeof(*building));
    snprintf(building->ident, sizeof(building->ident), "%s", ident);
    building->kind = parsed;
    size_t length = strlen(district);
    if (length >= sizeof(building->district)) return ST_SYNTAX;
    for (size_t index = 0; index < length; ++index) {
        building->district[index] =
            (char)tolower((unsigned char)district[index]);
    }
    building->district[length] = '\0';
    building->level = 1;
    return ST_OK;
}

int64_t dom_tax(const Building *building) {
    return dom_profile(building->kind)->tax * building->level;
}

int64_t dom_upkeep(const Building *building) {
    return dom_profile(building->kind)->upkeep * building->level;
}

int64_t dom_capacity(const Building *building) {
    return dom_profile(building->kind)->housing * building->level;
}

int64_t dom_jobs(const Building *building) {
    return dom_profile(building->kind)->jobs * building->level;
}

int64_t dom_clamp(int64_t value, int64_t low, int64_t high) {
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

int64_t dom_target_population(int64_t capacity, int64_t jobs) {
    if (capacity <= 0) return 0;
    return jobs + 5 < capacity ? jobs + 5 : capacity;
}

int64_t dom_move_population(int64_t current, int64_t target) {
    if (current == target) return current;
    int64_t gap = target - current;
    int64_t magnitude = gap < 0 ? -gap : gap;
    int64_t step = (magnitude + 7) / 8;
    if (gap > 0) return current + step < target ? current + step : target;
    return current - step > target ? current - step : target;
}

int64_t dom_happiness_target(int64_t population, int64_t capacity, int64_t jobs) {
    int64_t housing = 0;
    if (capacity > 0) {
        housing = population * 100 / capacity;
        if (housing > 100) housing = 100;
    }
    int64_t employment = 100;
    if (population > 0 && jobs <= 0) employment = 0;
    else if (population > 0) {
        employment = jobs * 100 / population;
        if (employment > 100) employment = 100;
    }
    return dom_clamp(25 + housing * 35 / 100 + employment * 40 / 100, 0, 100);
}

int64_t dom_move_happiness(int64_t current, int64_t target) {
    if (current < target) return current + 4 < target ? current + 4 : target;
    if (current > target) return current - 4 > target ? current - 4 : target;
    return current;
}
