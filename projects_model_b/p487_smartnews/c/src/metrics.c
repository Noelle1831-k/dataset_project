#include "common.h"

static int quality_order(const void *left, const void *right)
{
    int a = *(const int *)left;
    int b = *(const int *)right;
    return (a > b) - (a < b);
}

void met_format_article(const Article *article, char *out, size_t capacity)
{
    snprintf(out, capacity,
             "ARTICLE id=%s topic=%s source=%s score=%d quality=%d "
             "freshness=%d status=%s",
             article->id, article->topic, article->source, article->score,
             article->quality, article->freshness, article->status);
}

void met_report(const Registry *registry)
{
    int live = 0;
    int qualities[SN_MAX_ARTICLES];
    int quality_count = 0;
    long long total = 0;
    char names[SN_MAX_ARTICLES][25];
    int counts[SN_MAX_ARTICLES];
    int topic_count = 0;
    char users[SN_MAX_PREFS][25];
    int user_count = 0;

    for (int index = 0; index < registry->count; index++) {
        const Article *article = &registry->items[index];
        if (strcmp(article->status, "live") == 0) live++;
        qualities[quality_count++] = article->quality;
        total += article->quality;
        int topic_slot = -1;
        for (int slot = 0; slot < topic_count; slot++) {
            if (strcmp(names[slot], article->topic) == 0) {
                topic_slot = slot;
                break;
            }
        }
        if (topic_slot < 0) {
            topic_slot = topic_count;
            strcpy(names[topic_slot], article->topic);
            counts[topic_slot] = 0;
            topic_count++;
        }
        counts[topic_slot]++;
    }
    for (int index = 0; index < registry->pref_count; index++) {
        const Pref *pref = &registry->prefs[index];
        if (!pref->used) continue;
        bool seen = false;
        for (int slot = 0; slot < user_count; slot++) {
            if (strcmp(users[slot], pref->user) == 0) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            strcpy(users[user_count], pref->user);
            user_count++;
        }
    }

    qsort(qualities, (size_t)quality_count, sizeof(int), quality_order);
    long long average = 0;
    long long median = 0;
    int minimum = 0;
    int maximum = 0;
    if (quality_count > 0) {
        average = total * 100 / quality_count;
        int middle = quality_count / 2;
        if (quality_count % 2 == 1) {
            median = (long long)qualities[middle] * 100;
        } else {
            median = (long long)(qualities[middle - 1] + qualities[middle]) * 5000;
        }
        minimum = qualities[0];
        maximum = qualities[quality_count - 1];
    }
    const Article *leader = srch_top_article(registry->items, registry->count);
    const char *leader_id = leader == NULL ? "-" : leader->id;
    const char *topic_name = "-";
    int topic_leader = 0;
    for (int slot = 0; slot < topic_count; slot++) {
        if (slot == 0 || counts[slot] > topic_leader ||
            (counts[slot] == topic_leader && strcmp(names[slot], topic_name) < 0)) {
            topic_leader = counts[slot];
            topic_name = names[slot];
        }
    }
    printf("REPORT articles=%d live=%d muted=%d users=%d prefs=%d\n",
           registry->count, live, registry->count - live, user_count,
           registry->pref_count);
    printf("QUALITY avg_bp=%lld median_bp=%lld min=%d max=%d\n",
           average, median, minimum, maximum);
    printf("TOP_ARTICLE id=%s\n", leader_id);
    printf("TOPIC name=%s count=%d\n", topic_name, topic_leader);
}
