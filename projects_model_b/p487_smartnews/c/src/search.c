#include "common.h"

static int article_order(const void *left, const void *right)
{
    const Article *a = (const Article *)left;
    const Article *b = (const Article *)right;
    if (a->score != b->score) return b->score - a->score;
    if (a->quality != b->quality) return b->quality - a->quality;
    return strcmp(a->id, b->id);
}

static int ranked_order(const void *left, const void *right)
{
    const Ranked *a = (const Ranked *)left;
    const Ranked *b = (const Ranked *)right;
    if (a->relevance != b->relevance) return b->relevance - a->relevance;
    if (a->article.quality != b->article.quality) {
        return b->article.quality - a->article.quality;
    }
    return strcmp(a->article.id, b->article.id);
}

int srch_filter(const Article *items, int count, const FilterSpec *spec,
                Article *out)
{
    int rows = 0;
    for (int index = 0; index < count; index++) {
        const Article *article = &items[index];
        if (spec->has_topic && strcmp(article->topic, spec->topic) != 0) continue;
        if (spec->has_source && strcmp(article->source, spec->source) != 0) continue;
        if (spec->has_status && strcmp(article->status, spec->status) != 0) continue;
        if (article->score < spec->min_score) continue;
        out[rows] = *article;
        rows++;
    }
    qsort(out, (size_t)rows, sizeof(Article), article_order);
    return rows;
}

int srch_relevance(const Article *article, int weight)
{
    return 2 * article->score + article->quality + article->freshness +
           (weight * article->score) / 100;
}

int srch_rank(const Article *items, int count, const Pref *prefs, int pref_count,
              const char *user, int limit, Ranked *out)
{
    int rows = 0;
    for (int index = 0; index < count; index++) {
        const Article *article = &items[index];
        if (strcmp(article->status, "live") != 0) continue;
        int weight = -1;
        for (int slot = 0; slot < pref_count; slot++) {
            if (prefs[slot].used && strcmp(prefs[slot].user, user) == 0 &&
                strcmp(prefs[slot].topic, article->topic) == 0) {
                weight = prefs[slot].weight;
                break;
            }
        }
        if (weight < 0) continue;
        out[rows].article = *article;
        out[rows].relevance = srch_relevance(article, weight);
        rows++;
    }
    qsort(out, (size_t)rows, sizeof(Ranked), ranked_order);
    if (rows > limit) {
        rows = limit;
    }
    return rows;
}

const Article *srch_top_article(const Article *items, int count)
{
    if (count <= 0) return NULL;
    const Article *best = &items[0];
    for (int index = 1; index < count; index++) {
        const Article *candidate = &items[index];
        int cmp = article_order(best, candidate);
        if (cmp > 0) best = candidate;
    }
    return best;
}
