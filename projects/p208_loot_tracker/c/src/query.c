#include "app.h"

int query_parse_list(char (*tok)[TOK_LEN], int nt, ListPlan *plan) {
    long long limit = 0;
    if (nt != 4) {
        return 0;
    }
    if (strcmp(tok[0], "ALL") != 0 && !p_is_token(tok[0])) {
        return 0;
    }
    snprintf(plan->sort_key, sizeof(plan->sort_key), "%s", tok[1]);
    p_lower(plan->sort_key);
    if (strcmp(plan->sort_key, "id") != 0 && strcmp(plan->sort_key, "name") != 0 &&
        strcmp(plan->sort_key, "value") != 0 && strcmp(plan->sort_key, "qty") != 0 &&
        strcmp(plan->sort_key, "expires") != 0) {
        return 0;
    }
    if (!p_parse_int(tok[2], &limit) || !p_in_range(limit, 1, MAX_LIMIT)) {
        return 0;
    }
    if (strcmp(tok[3], "-") != 0 && !p_is_token(tok[3])) {
        return 0;
    }
    snprintf(plan->cat, sizeof(plan->cat), "%s", tok[0]);
    snprintf(plan->substr, sizeof(plan->substr), "%s", tok[3]);
    plan->limit = (int)limit;
    return 1;
}

static int match_category(const Item *item, const char *cat) {
    if (strcmp(cat, "ALL") == 0) {
        return 1;
    }
    return strcmp(item->cat, cat) == 0;
}

static int match_name(const Item *item, const char *substr) {
    char haystack[25];
    char needle[25];
    if (strcmp(substr, "-") == 0) {
        return 1;
    }
    snprintf(haystack, sizeof(haystack), "%s", item->name);
    snprintf(needle, sizeof(needle), "%s", substr);
    p_lower(haystack);
    p_lower(needle);
    return strstr(haystack, needle) != NULL;
}

int query_run_list(Store *store, char (*tok)[TOK_LEN], int nt, OutBuf *out) {
    static Item selected[MAX_ITEMS];
    ListPlan plan;
    int count = 0;
    int i = 0;
    int shown = 0;
    char row[LINE_LEN];
    if (!query_parse_list(tok, nt, &plan)) {
        return ERR_ARG;
    }
    for (i = 0; i < store->count; i += 1) {
        Item *item = &store->items[i];
        if (!match_category(item, plan.cat)) {
            continue;
        }
        if (!match_name(item, plan.substr)) {
            continue;
        }
        selected[count] = *item;
        count += 1;
    }
    rank_sort(selected, count, plan.sort_key);
    shown = count < plan.limit ? count : plan.limit;
    out_add1(out, "LIST %lld", (long long)shown);
    for (i = 0; i < shown; i += 1) {
        snprintf(row, sizeof(row), "%d %s %s %d %d %lld %d %s", selected[i].id,
                 selected[i].name, selected[i].cat, selected[i].qty, selected[i].value,
                 item_total(&selected[i]), selected[i].expires, item_status(&selected[i]));
        out_add(out, row);
    }
    return ERR_NONE;
}
