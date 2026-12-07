#include "common.h"

static const char *const INIT_ALLOWED[] = {"provinces"};
static const char *const REGISTER_ALLOWED[] = {"army", "owner", "strength"};
static const char *const ACT_ALLOWED[] = {"army", "target"};
static const char *const ROLLBACK_ALLOWED[] = {"steps"};
static const char *const FILTER_ALLOWED[] = {"owner", "terrain", "status", "min_garrison"};
static const char *const REPORT_ALLOWED[] = {"top"};

static void fail(const char *error) {
    printf("%s\n", error);
}

static bool decode_filters(const Request *request, FilterSet *filters, char *error) {
    memset(filters, 0, sizeof(*filters));
    if (lex_unknown(request, FILTER_ALLOWED, 4)) { snprintf(error, 24, "%s", "ERR ARG"); return false; }
    const char *owner = lex_field(request, "owner");
    if (owner != NULL) {
        if (!lex_parse_identifier(owner, filters->owner, error)) return false;
        filters->has_owner = true;
    }
    const char *terrain = lex_field(request, "terrain");
    if (terrain != NULL) {
        if (strcmp(terrain, "plains") != 0 && strcmp(terrain, "hills") != 0 &&
            strcmp(terrain, "forest") != 0 && strcmp(terrain, "fortress") != 0) {
            snprintf(error, 24, "%s", "ERR ARG");
            return false;
        }
        snprintf(filters->terrain, sizeof(filters->terrain), "%s", terrain);
        filters->has_terrain = true;
    }
    const char *status = lex_field(request, "status");
    if (status != NULL) {
        if (strcmp(status, "neutral") != 0 && strcmp(status, "held") != 0) {
            snprintf(error, 24, "%s", "ERR ARG");
            return false;
        }
        snprintf(filters->status, sizeof(filters->status), "%s", status);
        filters->has_status = true;
    }
    const char *minimum = lex_field(request, "min_garrison");
    if (minimum != NULL) {
        if (!lex_parse_integer(minimum, 0, 999, &filters->min_garrison, error)) return false;
        filters->has_min_garrison = true;
    }
    return true;
}

static bool handle_command(const Request *request, Registry *registry, Journal *journal) {
    if (request->error[0] != '\0') { fail(request->error); return false; }
    if (request->verb[0] == '\0') return false;
    if (strcmp(request->verb, "EXIT") == 0 || strcmp(request->verb, "QUIT") == 0) {
        if (request->field_count > 0) { fail("ERR ARG"); return false; }
        return true;
    }
    if (strcmp(request->verb, "INIT") == 0) {
        if (lex_unknown(request, INIT_ALLOWED, 1) || lex_missing(request, INIT_ALLOWED, 1)) {
            fail("ERR ARG");
            return false;
        }
        Mutation result;
        ops_initialize(registry, journal, lex_field(request, "provinces"), &result);
        if (result.error[0] != '\0') fail(result.error);
        else printf("OK INIT provinces=%" PRId64 " turn=%" PRId64 "\n", result.provinces, result.turn);
        return false;
    }
    if (strcmp(request->verb, "REGISTER") == 0) {
        if (lex_unknown(request, REGISTER_ALLOWED, 3) || lex_missing(request, REGISTER_ALLOWED, 3)) {
            fail("ERR ARG");
            return false;
        }
        Mutation result;
        ops_register(registry, journal, lex_field(request, "army"), lex_field(request, "owner"),
                     lex_field(request, "strength"), &result);
        if (result.error[0] != '\0') fail(result.error);
        else printf("OK REGISTER army=%s owner=%s strength=%" PRId64 " turn=%" PRId64 "\n",
                    result.army, result.owner, result.strength, result.turn);
        return false;
    }
    if (strcmp(request->verb, "ACT") == 0) {
        if (lex_unknown(request, ACT_ALLOWED, 2) || lex_missing(request, ACT_ALLOWED, 2)) {
            fail("ERR ARG");
            return false;
        }
        Mutation result;
        ops_act(registry, journal, lex_field(request, "army"), lex_field(request, "target"), &result);
        if (result.error[0] != '\0') fail(result.error);
        else printf("OK ACT army=%s target=%s result=%s owner=%s garrison=%" PRId64
                    " strength=%" PRId64 " turn=%" PRId64 "\n",
                    result.army, result.target, result.result, result.province_owner,
                    result.garrison, result.strength, result.turn);
        return false;
    }
    if (strcmp(request->verb, "ROLLBACK") == 0) {
        if (lex_unknown(request, ROLLBACK_ALLOWED, 1) || lex_missing(request, ROLLBACK_ALLOWED, 1)) {
            fail("ERR ARG");
            return false;
        }
        int64_t steps = 0;
        char error[24] = {0};
        if (!lex_parse_integer(lex_field(request, "steps"), 1, 12, &steps, error)) { fail(error); return false; }
        int depth = 0;
        char *problem = jrn_rollback(journal, registry, (int)steps, &depth);
        if (problem != NULL) fail(problem);
        else printf("OK ROLLBACK steps=%" PRId64 " entries=%d turn=%" PRId64 "\n",
                    steps, depth, registry->turn);
        return false;
    }
    if (strcmp(request->verb, "FILTER") == 0) {
        if (!registry->initialized) { fail("ERR STATE"); return false; }
        FilterSet filters;
        char error[24] = {0};
        if (!decode_filters(request, &filters, error)) { fail(error); return false; }
        Province selected[MAX_PROVINCES];
        int count = srch_filter(registry, &filters, selected, MAX_PROVINCES);
        printf("OK FILTER count=%d\n", count);
        for (int i = 0; i < count; i++) {
            char line[MAX_BUFFER];
            met_province(&selected[i], line, sizeof(line));
            printf("%s\n", line);
        }
        return false;
    }
    if (strcmp(request->verb, "REPORT") == 0) {
        if (!registry->initialized) { fail("ERR STATE"); return false; }
        if (lex_unknown(request, REPORT_ALLOWED, 1)) { fail("ERR ARG"); return false; }
        const char *raw = lex_field(request, "top");
        int64_t top = 0;
        char error[24] = {0};
        if (!lex_parse_integer(raw == NULL ? "0" : raw, 0, 12, &top, error)) { fail(error); return false; }
        OwnerRank rankings[MAX_OWNERS];
        int ranking_count = srch_rankings(registry, rankings, MAX_OWNERS);
        int64_t scores[MAX_OWNERS];
        for (int i = 0; i < ranking_count; i++) scores[i] = rankings[i].score;
        Summary summary;
        met_summary(scores, ranking_count, &summary);
        int64_t provinces = 0, armies = 0, garrison = 0;
        reg_totals(registry, &provinces, &armies, &garrison);
        char line[MAX_BUFFER];
        met_header(provinces, armies, ranking_count, &summary, line, sizeof(line));
        printf("%s\n", line);
        int shown = srch_top(ranking_count, (int)top);
        for (int i = 0; i < shown; i++) {
            met_rank(i + 1, &rankings[i], line, sizeof(line));
            printf("%s\n", line);
        }
        return false;
    }
    fail("ERR CMD");
    return false;
}

int main(void) {
    Registry registry;
    reg_init(&registry);
    Journal *journal = (Journal *)calloc(1, sizeof(Journal));
    if (journal == NULL) return 1;
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Request request;
        lex_parse_request(line, &request);
        if (handle_command(&request, &registry, journal)) break;
    }
    free(journal);
    return 0;
}
