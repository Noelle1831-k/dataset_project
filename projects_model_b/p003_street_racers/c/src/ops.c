#include "common.h"

static const char *CLASSES[] = {"stock", "muscle", "tuner"};
static const char *ROUTES[] = {"city", "highway", "alley"};
static const char *STAT_NAMES[] = {"speed", "handling", "nitro"};

int ops_route_score(const Racer *racer, const char *route, int traffic, int heat) {
    int base;
    int hazard;
    if (strcmp(route, "city") == 0) {
        base = 2 * racer->speed + 3 * racer->handling + 2 * racer->nitro + 40;
        hazard = 35 * traffic + 25 * heat;
    } else if (strcmp(route, "highway") == 0) {
        base = 4 * racer->speed + racer->handling + 2 * racer->nitro + 40;
        hazard = 30 * traffic + 30 * heat;
    } else {
        base = 2 * racer->speed + 2 * racer->handling + 4 * racer->nitro + 40;
        hazard = 45 * traffic + 20 * heat;
    }
    int score = base - hazard;
    return score > 0 ? score : 0;
}

int ops_busted(const Racer *racer, const char *route, int traffic, int heat) {
    if (heat >= 8 && racer->handling < 60) {
        return 1;
    }
    if (strcmp(route, "alley") == 0 && traffic >= 7 && racer->speed >= 85) {
        return 1;
    }
    return 0;
}

StatusCode ops_register(Registry *registry, Journal *journal,
                        const LexedLine *line, char *out, size_t cap) {
    static const char *required[] = {"id", "crew", "class", "speed", "handling", "nitro"};
    if (lex_missing(line, required, 6) || lex_extra(line, required, 6)) {
        snprintf(out, cap, "ERR ARG");
        return ST_BAD_ARG;
    }
    char rid[SR_NAME_LEN + 1];
    char crew[SR_NAME_LEN + 1];
    int speed;
    int handling;
    int nitro;
    int klass_index = lex_choice(lex_arg(line, "class"), CLASSES, 3);
    bool valid = lex_parse_name(lex_arg(line, "id"), rid)
        && lex_parse_name(lex_arg(line, "crew"), crew)
        && klass_index >= 0
        && lex_parse_int(lex_arg(line, "speed"), 0, 100, &speed)
        && lex_parse_int(lex_arg(line, "handling"), 0, 100, &handling)
        && lex_parse_int(lex_arg(line, "nitro"), 0, 100, &nitro);
    if (!valid) {
        snprintf(out, cap, "ERR ARG");
        return ST_BAD_ARG;
    }
    if (reg_find(registry, rid) != NULL) {
        snprintf(out, cap, "ERR EXISTS");
        return ST_BAD_ARG;
    }
    if (reg_count(registry) >= reg_limit(registry)) {
        snprintf(out, cap, "ERR LIMIT");
        return ST_BAD_ARG;
    }
    char label[32];
    snprintf(label, sizeof(label), "REGISTER %s", rid);
    jrn_record(journal, label, registry);
    Racer racer;
    dom_make_racer(&racer, rid, crew, CLASSES[klass_index], speed, handling, nitro);
    reg_add(registry, &racer);
    snprintf(out, cap, "OK REGISTER id=%s class=%s speed=%d handling=%d nitro=%d count=%d",
             racer.id, racer.klass, racer.speed, racer.handling, racer.nitro,
             reg_count(registry));
    return ST_OK;
}

StatusCode ops_tune(Registry *registry, Journal *journal,
                    const LexedLine *line, char *out, size_t cap) {
    static const char *required[] = {"id", "stat", "delta"};
    if (lex_missing(line, required, 3) || lex_extra(line, required, 3)) {
        snprintf(out, cap, "ERR ARG");
        return ST_BAD_ARG;
    }
    char rid[SR_NAME_LEN + 1];
    bool name_valid = lex_parse_name(lex_arg(line, "id"), rid);
    int stat_index = lex_choice(lex_arg(line, "stat"), STAT_NAMES, 3);
    int delta;
    bool delta_valid = lex_parse_int(lex_arg(line, "delta"), -20, 20, &delta);
    if (!name_valid || stat_index < 0 || !delta_valid) {
        snprintf(out, cap, "ERR ARG");
        return ST_BAD_ARG;
    }
    Racer *racer = reg_find(registry, rid);
    if (racer == NULL) {
        snprintf(out, cap, "ERR NOT_FOUND");
        return ST_NOT_FOUND;
    }
    char label[32];
    snprintf(label, sizeof(label), "TUNE %s", rid);
    jrn_record(journal, label, registry);
    int value = dom_clamp(dom_stat_value(racer, STAT_NAMES[stat_index]) + delta);
    dom_set_stat(racer, STAT_NAMES[stat_index], value);
    snprintf(out, cap, "OK TUNE id=%s stat=%s value=%d",
             rid, STAT_NAMES[stat_index], value);
    return ST_OK;
}

StatusCode ops_run(Registry *registry, Journal *journal,
                   const LexedLine *line, char *out, size_t cap) {
    static const char *required[] = {"id", "route", "traffic", "heat"};
    if (lex_missing(line, required, 4) || lex_extra(line, required, 4)) {
        snprintf(out, cap, "ERR ARG");
        return ST_BAD_ARG;
    }
    char rid[SR_NAME_LEN + 1];
    bool name_valid = lex_parse_name(lex_arg(line, "id"), rid);
    int route_index = lex_choice(lex_arg(line, "route"), ROUTES, 3);
    int traffic;
    int heat;
    bool numbers_valid = lex_parse_int(lex_arg(line, "traffic"), 0, 10, &traffic)
        && lex_parse_int(lex_arg(line, "heat"), 0, 10, &heat);
    if (!name_valid || route_index < 0 || !numbers_valid) {
        snprintf(out, cap, "ERR ARG");
        return ST_BAD_ARG;
    }
    Racer *racer = reg_find(registry, rid);
    if (racer == NULL) {
        snprintf(out, cap, "ERR NOT_FOUND");
        return ST_NOT_FOUND;
    }
    char label[32];
    snprintf(label, sizeof(label), "RUN %s", rid);
    jrn_record(journal, label, registry);
    const char *route = ROUTES[route_index];
    int busted = ops_busted(racer, route, traffic, heat);
    int score = ops_route_score(racer, route, traffic, heat);
    if (busted != 0) {
        score = 0;
    }
    reg_record(registry, racer, score, busted);
    racer->runs += 1;
    racer->total += score;
    if (score > racer->best) {
        racer->best = score;
    }
    racer->busts += busted;
    racer->last_score = score;
    snprintf(out, cap, "OK RUN id=%s route=%s score=%d busted=%d total=%d",
             rid, route, score, busted, racer->total);
    return ST_OK;
}

StatusCode ops_undo(Registry *registry, Journal *journal,
                    const LexedLine *line, char *out, size_t cap) {
    if (line->arg_count > 0) {
        snprintf(out, cap, "ERR ARG");
        return ST_BAD_ARG;
    }
    char label[32];
    if (!jrn_undo(journal, registry, label, sizeof(label))) {
        snprintf(out, cap, "ERR EMPTY");
        return ST_EMPTY;
    }
    snprintf(out, cap, "OK UNDO action=%s count=%d", label, reg_count(registry));
    return ST_OK;
}
