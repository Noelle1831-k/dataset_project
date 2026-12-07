#include "common.hpp"
using namespace std;
using namespace engine;

constexpr i64 QUALITY_MAX = 100;

static i64 capped_length(const Article& article) {
    return article.length < 1000 ? article.length : 1000;
}

bool engine::valid_article(const Article& article) {
    if (article.id.empty() || article.id.size() > 24) return false;
    if (article.topic.empty() || article.topic.size() > 24) return false;
    if (article.source.empty() || article.source.size() > 24) return false;
    if (article.quality < 0 || article.quality > QUALITY_MAX) return false;
    if (article.length < 1 || article.length > 100000) return false;
    return article.seq >= 0;
}

i64 engine::article_score(const Article& article, i64 preference) {
    i64 capped = capped_length(article);
    i64 brevity = 1000 - capped;
    return preference * 1000000 + article.quality * 10000 + brevity;
}
