#include "common.h"

static const char *const UPDATE_ALLOWED[] = {
    "id", "topic", "source", "score", "quality", "freshness", "status", NULL
};
static const char *const ID_ONLY[] = { "id", NULL };
static const char *const USER_LIMIT[] = { "user", "limit", NULL };
static const char *const USER_ONLY[] = { "user", NULL };
static const char *const FILTER_ALLOWED[] = {
    "topic", "source", "status", "min_score", NULL
};
static const char *const ROLLBACK_ALLOWED[] = { "n", NULL };
static const char *const NONE[] = { NULL };

StatusCode ops_register(App *app, const Line *line)
{
    Article article;
    StatusCode status = dom_build_article(line, &article);
    if (status != ST_OK) return status;
    if (reg_find(&app->registry, article.id) >= 0) return ST_DUPLICATE;
    jrn_capture(&app->journal, &app->registry);
    status = reg_add(&app->registry, &article);
    if (status != ST_OK) return status;
    printf("OK REGISTER id=%s articles=%d\n", article.id, app->registry.count);
    return ST_OK;
}

StatusCode ops_update(App *app, const Line *line)
{
    StatusCode status = lex_check(line, UPDATE_ALLOWED, ID_ONLY);
    if (status != ST_OK) return status;
    char id[25];
    status = lex_word(line, "id", 24, true, id);
    if (status != ST_OK) return status;
    int index = reg_find(&app->registry, id);
    if (index < 0) return ST_NOT_FOUND;
    Article patched;
    status = dom_patch_article(&app->registry.items[index], line, &patched);
    if (status != ST_OK) return status;
    jrn_capture(&app->journal, &app->registry);
    status = reg_replace(&app->registry, &patched);
    if (status != ST_OK) return status;
    printf("OK UPDATE id=%s\n", patched.id);
    return ST_OK;
}

StatusCode ops_remove(App *app, const Line *line)
{
    StatusCode status = lex_check(line, ID_ONLY, ID_ONLY);
    if (status != ST_OK) return status;
    char id[25];
    status = lex_word(line, "id", 24, true, id);
    if (status != ST_OK) return status;
    if (reg_find(&app->registry, id) < 0) return ST_NOT_FOUND;
    jrn_capture(&app->journal, &app->registry);
    status = reg_remove(&app->registry, id);
    if (status != ST_OK) return status;
    printf("OK REMOVE id=%s articles=%d\n", id, app->registry.count);
    return ST_OK;
}

StatusCode ops_pref(App *app, const Line *line)
{
    Pref pref;
    StatusCode status = dom_build_pref(line, &pref);
    if (status != ST_OK) return status;
    jrn_capture(&app->journal, &app->registry);
    reg_set_pref(&app->registry, &pref);
    printf("OK PREF user=%s topic=%s weight=%d\n",
           pref.user, pref.topic, pref.weight);
    return ST_OK;
}

StatusCode ops_recommend(App *app, const Line *line)
{
    StatusCode status = lex_check(line, USER_LIMIT, USER_ONLY);
    if (status != ST_OK) return status;
    char user[25];
    status = lex_word(line, "user", 24, true, user);
    if (status != ST_OK) return status;
    if (!reg_has_user(&app->registry, user)) return ST_EMPTY;
    int limit = 0;
    status = dom_parse_limit(line, &limit);
    if (status != ST_OK) return status;
    Ranked ranked[SN_MAX_ARTICLES];
    int count = srch_rank(app->registry.items, app->registry.count,
                          app->registry.prefs, app->registry.pref_count,
                          user, limit, ranked);
    printf("RECOMMEND count=%d\n", count);
    for (int index = 0; index < count; index++) {
        printf("RANK rank=%d id=%s relevance=%d\n", index + 1,
               ranked[index].article.id, ranked[index].relevance);
    }
    return ST_OK;
}

StatusCode ops_filter(App *app, const Line *line)
{
    StatusCode status = lex_check(line, FILTER_ALLOWED, NONE);
    if (status != ST_OK) return status;
    FilterSpec spec;
    memset(&spec, 0, sizeof(spec));
    if (lex_field(line, "topic") >= 0) {
        status = lex_word(line, "topic", 24, true, spec.topic);
        if (status != ST_OK) return status;
        spec.has_topic = true;
    }
    if (lex_field(line, "source") >= 0) {
        status = lex_word(line, "source", 24, true, spec.source);
        if (status != ST_OK) return status;
        spec.has_source = true;
    }
    if (lex_field(line, "status") >= 0) {
        status = dom_parse_status(line->vals[lex_field(line, "status")], spec.status);
        if (status != ST_OK) return status;
        spec.has_status = true;
    }
    long long minimum = 0;
    status = lex_int(line, "min_score", 0, 100, false, 0, &minimum);
    if (status != ST_OK) return status;
    spec.min_score = (int)minimum;
    Article rows[SN_MAX_ARTICLES];
    int count = srch_filter(app->registry.items, app->registry.count, &spec, rows);
    printf("FILTER count=%d\n", count);
    for (int index = 0; index < count; index++) {
        const Article *article = &rows[index];
        printf("ITEM id=%s topic=%s source=%s score=%d quality=%d "
               "freshness=%d status=%s\n",
               article->id, article->topic, article->source, article->score,
               article->quality, article->freshness, article->status);
    }
    return ST_OK;
}

StatusCode ops_inspect(App *app, const Line *line)
{
    StatusCode status = lex_check(line, ID_ONLY, ID_ONLY);
    if (status != ST_OK) return status;
    char id[25];
    status = lex_word(line, "id", 24, true, id);
    if (status != ST_OK) return status;
    int index = reg_find(&app->registry, id);
    if (index < 0) return ST_NOT_FOUND;
    char output[256];
    met_format_article(&app->registry.items[index], output, sizeof(output));
    printf("%s\n", output);
    return ST_OK;
}

StatusCode ops_report(App *app, const Line *line)
{
    StatusCode status = lex_check(line, NONE, NONE);
    if (status != ST_OK) return status;
    met_report(&app->registry);
    return ST_OK;
}

StatusCode ops_rollback(App *app, const Line *line)
{
    StatusCode status = lex_check(line, ROLLBACK_ALLOWED, NONE);
    if (status != ST_OK) return status;
    long long amount = 1;
    status = lex_int(line, "n", 1, 64, false, 1, &amount);
    if (status != ST_OK) return status;
    int restored = 0;
    status = jrn_rollback(&app->journal, (int)amount, &app->registry, &restored);
    if (status != ST_OK) return status;
    printf("OK ROLLBACK restored=%d remaining=%zu articles=%d prefs=%d\n",
           restored, jrn_size(&app->journal), app->registry.count,
           app->registry.pref_count);
    return ST_OK;
}

const char *status_text(StatusCode status)
{
    switch (status) {
        case ST_SYNTAX: return "SYNTAX";
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_RANGE: return "RANGE";
        case ST_EMPTY: return "EMPTY";
        case ST_OK: break;
    }
    return "STATE";
}
