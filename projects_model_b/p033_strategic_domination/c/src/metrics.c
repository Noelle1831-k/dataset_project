#include "common.h"

void met_render_row(const Territory *item, char *out, size_t cap) {
    snprintf(out, cap, "ROW id=%s faction=%s terrain=%s troops=%" PRId64 " supply=%" PRId64
        " intel=%" PRId64 " score=%" PRId64 " status=%s", item->id, item->faction,
        dom_terrain_name(item->terrain), item->troops, item->supply, item->intel,
        dom_score(item), dom_status_name(dom_status(item)));
}

void met_render_territory(const Territory *item, char *out, size_t cap) {
    snprintf(out, cap, "TERRITORY id=%s faction=%s terrain=%s troops=%" PRId64 " supply=%" PRId64
        " intel=%" PRId64 " score=%" PRId64 " status=%s", item->id, item->faction,
        dom_terrain_name(item->terrain), item->troops, item->supply, item->intel,
        dom_score(item), dom_status_name(dom_status(item)));
}

void met_render_rank(int position, const Territory *item, char *out, size_t cap) {
    snprintf(out, cap, "RANK pos=%d id=%s faction=%s score=%" PRId64,
        position, item->id, item->faction, dom_score(item));
}

void met_render_stats(const Registry *reg, char *out, size_t cap) {
    if (reg->count == 0) {
        snprintf(out, cap, "STATS count=0 factions=0 total_troops=0 total_supply=0 "
            "total_intel=0 avg_score=0 median_score=0 p90_score=0 top_faction=none");
        return;
    }
    int64_t scores[DOM_MAX_TERRITORIES];
    char names[DOM_MAX_TERRITORIES][17];
    int64_t totals[DOM_MAX_TERRITORIES];
    int factions = 0;
    int64_t total_troops = 0, total_supply = 0, total_intel = 0, total_score = 0;
    for (int i = 0; i < reg->count; i++) {
        const Territory *item = &reg->items[i];
        int64_t score = dom_score(item);
        scores[i] = score;
        total_troops += item->troops;
        total_supply += item->supply;
        total_intel += item->intel;
        total_score += score;
        int found = -1;
        for (int f = 0; f < factions; f++) if (strcmp(names[f], item->faction) == 0) found = f;
        if (found < 0) {
            found = factions++;
            strcpy(names[found], item->faction);
            totals[found] = 0;
        }
        totals[found] += score;
    }
    for (int i = 1; i < reg->count; i++) {
        int64_t key = scores[i];
        int j = i - 1;
        while (j >= 0 && key < scores[j]) { scores[j + 1] = scores[j]; j--; }
        scores[j + 1] = key;
    }
    int top = 0;
    for (int f = 1; f < factions; f++) {
        if (totals[f] > totals[top] || (totals[f] == totals[top] && strcmp(names[f], names[top]) < 0)) top = f;
    }
    snprintf(out, cap, "STATS count=%d factions=%d total_troops=%" PRId64 " total_supply=%" PRId64
        " total_intel=%" PRId64 " avg_score=%" PRId64 " median_score=%" PRId64
        " p90_score=%" PRId64 " top_faction=%s", reg->count, factions, total_troops,
        total_supply, total_intel, total_score / reg->count, scores[(reg->count - 1) / 2],
        scores[((reg->count - 1) * 9) / 10], names[top]);
}
