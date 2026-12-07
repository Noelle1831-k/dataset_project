#include "common.h"
const char *const dom_categories[] = {"museum", "landmark", "festival", "gallery", "heritage"};
const int dom_category_count = 5;
int dom_category_ok(const char *value)
{
    int i;
    for (i = 0; i < dom_category_count; ++i) {
        if (strcmp(value, dom_categories[i]) == 0) {
            return 1;
        }
    }
    return 0;
}
int64_t dom_score(const Site *site)
{
    return site->rating * 100 + (1000000 - site->cost) / 1000;
}
void dom_site_line(const Site *site, char *out, size_t size)
{
    snprintf(out, size, "%s %s %s %s %" PRId64 " %" PRId64,
             site->id, site->country, site->city, site->category, site->rating, site->cost);
}
void dom_canonical_line(const Site *site, char *out, size_t size)
{
    snprintf(out, size, "SITE id=%s country=%s city=%s category=%s rating=%" PRId64
             " cost=%" PRId64 " score=%" PRId64,
             site->id, site->country, site->city, site->category,
             site->rating, site->cost, dom_score(site));
}
const char *dom_code(StatusCode status)
{
    switch (status) {
    case ST_BAD_ARG: return "BAD_ARG";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_BAD_FIELD: return "BAD_FIELD";
    case ST_BAD_CATEGORY: return "BAD_CATEGORY";
    case ST_DUP_ID: return "DUP_ID";
    case ST_RANGE: return "RANGE";
    case ST_BAD_FILTER: return "BAD_FILTER";
    case ST_UNKNOWN: return "UNKNOWN";
    default: return "OK";
    }
}
void dom_error(StatusCode status)
{
    printf("ERR %s\n", dom_code(status));
}
