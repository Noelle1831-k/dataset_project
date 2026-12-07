#include "common.h"
static int copy_text(char *target, size_t size, const char *source)
{
    size_t length = strlen(source);
    if (length >= size) {
        return 0;
    }
    memcpy(target, source, length + 1);
    return 1;
}
void ops_register(Registry *registry, Journal *journal, char **args, int argc)
{
    Site site;
    int64_t rating = 0;
    int64_t cost = 0;
    if (argc != 6 || !lex_valid_token(args[0], 24) ||
        !lex_valid_token(args[1], 24) || !lex_valid_token(args[2], 24)) {
        dom_error(ST_BAD_ARG);
        return;
    }
    if (!lex_parse_i64(args[4], 0, 100, &rating) ||
        !lex_parse_i64(args[5], 0, 1000000, &cost)) {
        dom_error(ST_BAD_ARG);
        return;
    }
    if (!dom_category_ok(args[3])) {
        dom_error(ST_BAD_CATEGORY);
        return;
    }
    memset(&site, 0, sizeof(site));
    copy_text(site.id, sizeof(site.id), args[0]);
    copy_text(site.country, sizeof(site.country), args[1]);
    copy_text(site.city, sizeof(site.city), args[2]);
    copy_text(site.category, sizeof(site.category), args[3]);
    site.rating = rating;
    site.cost = cost;
    if (!reg_add(registry, &site)) {
        dom_error(ST_DUP_ID);
        return;
    }
    jrn_record(registry, journal);
    printf("OK REGISTER %s\n", args[0]);
}
void ops_update(Registry *registry, Journal *journal, char **args, int argc)
{
    int index;
    Site *site;
    int64_t parsed = 0;
    if (argc != 3) {
        dom_error(ST_BAD_ARG);
        return;
    }
    index = reg_find(registry, args[0]);
    if (index < 0) {
        dom_error(ST_NOT_FOUND);
        return;
    }
    site = &registry->items[index];
    if (strcmp(args[1], "rating") == 0 || strcmp(args[1], "cost") == 0) {
        int is_rating = strcmp(args[1], "rating") == 0;
        if (!lex_parse_i64(args[2], 0, is_rating ? 100 : 1000000, &parsed)) {
            dom_error(ST_BAD_ARG);
            return;
        }
        if (is_rating) {
            site->rating = parsed;
        } else {
            site->cost = parsed;
        }
    } else if (strcmp(args[1], "category") == 0) {
        if (!dom_category_ok(args[2])) {
            dom_error(ST_BAD_ARG);
            return;
        }
        copy_text(site->category, sizeof(site->category), args[2]);
    } else if (strcmp(args[1], "country") == 0 || strcmp(args[1], "city") == 0) {
        if (!lex_valid_token(args[2], 24)) {
            dom_error(ST_BAD_ARG);
            return;
        }
        if (strcmp(args[1], "country") == 0) {
            copy_text(site->country, sizeof(site->country), args[2]);
        } else {
            copy_text(site->city, sizeof(site->city), args[2]);
        }
    } else {
        dom_error(ST_BAD_FIELD);
        return;
    }
    jrn_record(registry, journal);
    printf("OK UPDATE %s %s\n", args[0], args[1]);
}
void ops_remove(Registry *registry, Journal *journal, char **args, int argc)
{
    if (argc != 1) {
        dom_error(ST_BAD_ARG);
        return;
    }
    if (!reg_remove(registry, args[0])) {
        dom_error(ST_NOT_FOUND);
        return;
    }
    jrn_record(registry, journal);
    printf("OK REMOVE %s\n", args[0]);
}
void ops_rollback(Registry *registry, Journal *journal, char **args, int argc)
{
    int64_t steps = 1;
    int new_size = 0;
    if (argc > 1) {
        dom_error(ST_BAD_ARG);
        return;
    }
    if (argc == 1 && !lex_parse_i64(args[0], 0, 10000, &steps)) {
        dom_error(ST_BAD_ARG);
        return;
    }
    if (!jrn_rollback(registry, journal, steps, &new_size)) {
        dom_error(ST_RANGE);
        return;
    }
    printf("OK ROLLBACK %" PRId64 " %d\n", steps, new_size);
}
