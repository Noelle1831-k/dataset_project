#include "common.h"

static const int64_t BREVITY_CAP = 1000;

int64_t dom_brevity(const Article *article) {
    int64_t capped = article->length;
    if (capped >= BREVITY_CAP) capped = BREVITY_CAP;
    return BREVITY_CAP - capped;
}

bool dom_valid(const Article *article) {
    if (article == NULL) return false;
    if (article->id[0] == '\0' || strlen(article->id) > SLUG_MAX) return false;
    if (article->topic[0] == '\0' || strlen(article->topic) > SLUG_MAX) return false;
    if (article->source[0] == '\0' || strlen(article->source) > SLUG_MAX) return false;
    if (article->quality < 0 || article->quality > 100) return false;
    if (article->length < 1 || article->length > 100000) return false;
    return article->seq >= 0;
}

int64_t dom_score(const Article *article, int64_t preference) {
    int64_t brevity = dom_brevity(article);
    return preference * 1000000 + article->quality * 10000 + brevity;
}
