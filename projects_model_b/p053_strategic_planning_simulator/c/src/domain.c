#include "common.h"

typedef struct {
    const char *name;
    int weight;
    int multiplier;
} SectorInfo;

static const SectorInfo SECTORS[] = {
    {"civil", 0, 9500},
    {"defense", 3, 11000},
    {"research", 2, 10500},
    {"infra", 1, 9000}
};

static const SectorInfo *dom_sector(const char *sector) {
    size_t index;
    for (index = 0; index < sizeof(SECTORS) / sizeof(SECTORS[0]); index++) {
        if (strcmp(SECTORS[index].name, sector) == 0) {
            return &SECTORS[index];
        }
    }
    return NULL;
}

bool dom_valid_token(const char *text, size_t limit) {
    if (text == NULL) {
        return false;
    }
    size_t length = strlen(text);
    if (length == 0 || length > limit) {
        return false;
    }
    size_t index;
    for (index = 0; index < length; index++) {
        char ch = text[index];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool dom_valid_sector(const char *sector) {
    return dom_sector(sector) != NULL;
}

const char *dom_plan_status(const Plan *plan) {
    if (plan->progress >= plan->cost) {
        return "complete";
    }
    if (plan->progress > 0) {
        return "active";
    }
    return "pending";
}

int64_t dom_ratio_bp(const Plan *plan) {
    return (plan->progress * 10000) / plan->cost;
}

int64_t dom_score_plan(const Plan *plan) {
    const SectorInfo *info = dom_sector(plan->sector);
    int64_t multiplier = 12 + plan->priority * 3 + info->weight;
    return (dom_ratio_bp(plan) * multiplier) / 100;
}

char dom_grade_for(int64_t score) {
    if (score >= 2200) return 'A';
    if (score >= 1600) return 'B';
    if (score >= 1000) return 'C';
    if (score >= 500) return 'D';
    return 'F';
}

int64_t dom_effective_gain(int64_t amount, const char *sector) {
    const SectorInfo *info = dom_sector(sector);
    int64_t gain = (amount * info->multiplier) / 10000;
    return gain < 1 ? 1 : gain;
}
