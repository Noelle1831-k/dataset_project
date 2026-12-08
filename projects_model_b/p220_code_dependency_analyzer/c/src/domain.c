#include "common.h"

bool dom_valid_loc(int64_t loc)
{
    return loc >= 0 && loc <= MAX_LOC;
}

bool dom_edge_allowed(const char *src, const char *dst)
{
    if (src == NULL || dst == NULL) {
        return false;
    }
    if (src[0] == '\0' || dst[0] == '\0') {
        return false;
    }
    return strcmp(src, dst) != 0;
}

bool dom_valid_transition(int64_t before, int64_t after)
{
    if (before < 0 || after < 0) {
        return false;
    }
    return before <= after;
}

int64_t dom_density_bp(int64_t nodes, int64_t edges)
{
    if (nodes <= 1) {
        return 0;
    }
    int64_t denom = nodes * (nodes - 1);
    if (denom <= 0) {
        return 0;
    }
    return (edges * 10000) / denom;
}

void dom_format_pair(char *buf, size_t cap, const char *src, const char *dst)
{
    snprintf(buf, cap, "%s>%s", src, dst);
}
