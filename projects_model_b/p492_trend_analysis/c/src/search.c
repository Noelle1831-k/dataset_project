#include "common.h"

static const char *FILTER_ALLOWED[] = {
    "id", "category", "min_reach", "max_reach", "min_score",
    "max_score", "sentiment", "sort", "order", "limit"
};

static StatusCode parse_choice(const char *text, const char *const *choices,
                               int count, char *out, size_t capacity) {
    const size_t length = strlen(text);
    if (length >= capacity) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < length; ++index) {
        out[index] = (char)tolower((unsigned char)text[index]);
    }
    out[length] = '\0';
    for (int index = 0; index < count; ++index) {
        if (strcmp(out, choices[index]) == 0) {
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

static StatusCode decode_filter(const Tokens *tokens, int start, FilterQuery *query) {
    Pairs pairs;
    StatusCode status = lex_parse_pairs(tokens, start, FILTER_ALLOWED, 10, &pairs);
    if (status != ST_OK) {
        return status;
    }
    memset(query, 0, sizeof(*query));
    memcpy(query->sort, "score", 6);
    memcpy(query->order, "desc", 5);
    query->limit = 500;
    const char *text = pairs_get(&pairs, "id");
    if (text != NULL) {
        if (!dom_valid_word(text, 16, "_")) {
            return ST_BAD_ARG;
        }
        memcpy(query->id, text, strlen(text) + 1);
        query->has_id = true;
    }
    text = pairs_get(&pairs, "category");
    if (text != NULL) {
        status = lex_parse_category(text, query->category);
        if (status != ST_OK) {
            return status;
        }
        query->has_category = true;
    }
    text = pairs_get(&pairs, "min_reach");
    if (text != NULL) {
        status = lex_parse_int(text, 0, 1000000, &query->min_reach);
        if (status != ST_OK) {
            return status;
        }
        query->has_min_reach = true;
    }
    text = pairs_get(&pairs, "max_reach");
    if (text != NULL) {
        status = lex_parse_int(text, 0, 1000000, &query->max_reach);
        if (status != ST_OK) {
            return status;
        }
        query->has_max_reach = true;
    }
    text = pairs_get(&pairs, "min_score");
    if (text != NULL) {
        status = lex_parse_int(text, 0, 2000000, &query->min_score);
        if (status != ST_OK) {
            return status;
        }
        query->has_min_score = true;
    }
    text = pairs_get(&pairs, "max_score");
    if (text != NULL) {
        status = lex_parse_int(text, 0, 2000000, &query->max_score);
        if (status != ST_OK) {
            return status;
        }
        query->has_max_score = true;
    }
    text = pairs_get(&pairs, "sentiment");
    if (text != NULL) {
        status = lex_parse_int(text, -100, 100, &query->sentiment);
        if (status != ST_OK) {
            return status;
        }
        query->has_sentiment = true;
    }
    text = pairs_get(&pairs, "sort");
    if (text != NULL) {
        static const char *SORTS[] = {"score", "reach", "sentiment", "id"};
        status = parse_choice(text, SORTS, 4, query->sort, sizeof(query->sort));
        if (status != ST_OK) {
            return status;
        }
    }
    text = pairs_get(&pairs, "order");
    if (text != NULL) {
        static const char *ORDERS[] = {"asc", "desc"};
        status = parse_choice(text, ORDERS, 2, query->order, sizeof(query->order));
        if (status != ST_OK) {
            return status;
        }
    }
    text = pairs_get(&pairs, "limit");
    if (text != NULL) {
        status = lex_parse_int(text, 1, 500, &query->limit);
        if (status != ST_OK) {
            return status;
        }
    }
    return ST_OK;
}

static bool matches(const Entity *entity, const FilterQuery *query) {
    if (query->has_id && strcmp(entity->id, query->id) != 0) {
        return false;
    }
    if (query->has_category && strcmp(entity->category, query->category) != 0) {
        return false;
    }
    if (query->has_min_reach && entity->reach < query->min_reach) {
        return false;
    }
    if (query->has_max_reach && entity->reach > query->max_reach) {
        return false;
    }
    const int64_t score = dom_score(entity);
    if (query->has_min_score && score < query->min_score) {
        return false;
    }
    if (query->has_max_score && score > query->max_score) {
        return false;
    }
    if (query->has_sentiment && entity->sentiment != query->sentiment) {
        return false;
    }
    return true;
}

static bool comes_before(const Entity *left, const Entity *right,
                         const FilterQuery *query) {
    const bool descending = strcmp(query->order, "desc") == 0;
    if (strcmp(query->sort, "id") == 0) {
        const int compare = strcmp(left->id, right->id);
        return descending ? compare > 0 : compare < 0;
    }
    int64_t a = 0;
    int64_t b = 0;
    if (strcmp(query->sort, "reach") == 0) {
        a = left->reach;
        b = right->reach;
    } else if (strcmp(query->sort, "sentiment") == 0) {
        a = left->sentiment;
        b = right->sentiment;
    } else {
        a = dom_score(left);
        b = dom_score(right);
    }
    if (a != b) {
        return descending ? a > b : a < b;
    }
    return strcmp(left->id, right->id) < 0;
}

static void sort_selected(Entity *items, int count, const FilterQuery *query) {
    for (int index = 1; index < count; ++index) {
        const Entity key = items[index];
        int position = index - 1;
        while (position >= 0 && comes_before(&key, &items[position], query)) {
            items[position + 1] = items[position];
            --position;
        }
        items[position + 1] = key;
    }
}

StatusCode srch_filter(const Registry *registry, const Tokens *tokens, int start) {
    FilterQuery query;
    StatusCode status = decode_filter(tokens, start, &query);
    if (status != ST_OK) {
        return status;
    }
    Entity source[MAX_ITEMS];
    Entity selected[MAX_ITEMS];
    const int total = reg_values(registry, source, MAX_ITEMS);
    int count = 0;
    for (int index = 0; index < total; ++index) {
        if (matches(&source[index], &query)) {
            selected[count] = source[index];
            ++count;
        }
    }
    sort_selected(selected, count, &query);
    if (count > query.limit) {
        count = (int)query.limit;
    }
    printf("FILTER count=%d\n", count);
    for (int index = 0; index < count; ++index) {
        const Entity *entity = &selected[index];
        printf("ITEM id=%s topic=%s category=%s sentiment=%" PRId64
               " reach=%" PRId64 " engagement=%" PRId64 " score=%" PRId64 "\n",
               entity->id, entity->topic, entity->category, entity->sentiment,
               entity->reach, entity->engagement, dom_score(entity));
    }
    return ST_OK;
}

static bool leader_before(const Entity *left, const Entity *right) {
    const int64_t a = dom_score(left);
    const int64_t b = dom_score(right);
    if (a != b) {
        return a > b;
    }
    return strcmp(left->id, right->id) < 0;
}

StatusCode srch_leaderboard(const Registry *registry, const Tokens *tokens, int start) {
    static const char *ALLOWED[] = {"category", "k"};
    Pairs pairs;
    StatusCode status = lex_parse_pairs(tokens, start, ALLOWED, 2, &pairs);
    if (status != ST_OK) {
        return status;
    }
    bool has_category = false;
    char category[CATEGORY_CAP];
    memset(category, 0, sizeof(category));
    const char *text = pairs_get(&pairs, "category");
    if (text != NULL) {
        status = lex_parse_category(text, category);
        if (status != ST_OK) {
            return status;
        }
        has_category = true;
    }
    int64_t k = 5;
    text = pairs_get(&pairs, "k");
    if (text != NULL) {
        status = lex_parse_int(text, 1, 500, &k);
        if (status != ST_OK) {
            return status;
        }
    }
    Entity source[MAX_ITEMS];
    Entity pool[MAX_ITEMS];
    const int total = reg_values(registry, source, MAX_ITEMS);
    int count = 0;
    for (int index = 0; index < total; ++index) {
        if (!has_category || strcmp(source[index].category, category) == 0) {
            pool[count] = source[index];
            ++count;
        }
    }
    for (int index = 1; index < count; ++index) {
        const Entity key = pool[index];
        int position = index - 1;
        while (position >= 0 && leader_before(&key, &pool[position])) {
            pool[position + 1] = pool[position];
            --position;
        }
        pool[position + 1] = key;
    }
    if (count > k) {
        count = (int)k;
    }
    printf("LEADERBOARD count=%d\n", count);
    for (int index = 0; index < count; ++index) {
        printf("RANK %d id=%s score=%" PRId64 "\n", index + 1, pool[index].id,
               dom_score(&pool[index]));
    }
    return ST_OK;
}
