#include "common.h"

static const char *CATEGORY_NAMES[5] = {
    "malware", "ransomware", "pup", "integrity", "suspicious"
};
static const char *STATUS_NAMES[4] = {
    "OPEN", "QUARANTINED", "IGNORED", "CLEARED"
};

static void copy_text(char *dst, size_t cap, const char *src)
{
    size_t len = strlen(src);
    if (len >= cap) {
        len = cap - 1;
    }
    if (len > 0) {
        memcpy(dst, src, len);
    }
    dst[len] = '\0';
}

int dom_weight(int category)
{
    switch (category) {
    case CAT_MALWARE:
        return 4;
    case CAT_RANSOMWARE:
        return 5;
    case CAT_PUP:
        return 2;
    case CAT_INTEGRITY:
        return 3;
    case CAT_SUSPICIOUS:
        return 2;
    default:
        return 0;
    }
}

int dom_category_from_name(const char *name)
{
    for (int i = 0; i < 5; i += 1) {
        if (strcmp(name, CATEGORY_NAMES[i]) == 0) {
            return i;
        }
    }
    return -1;
}

const char *dom_category_name(int category)
{
    if (category < 0 || category > 4) {
        return "NONE";
    }
    return CATEGORY_NAMES[category];
}

int dom_status_from_name(const char *name)
{
    for (int i = 0; i < 4; i += 1) {
        if (strcmp(name, STATUS_NAMES[i]) == 0) {
            return i;
        }
    }
    return -1;
}

const char *dom_status_name(int status)
{
    if (status < 0 || status > 3) {
        return "OPEN";
    }
    return STATUS_NAMES[status];
}

int64_t dom_threat(int64_t risk, int category)
{
    return (risk * (int64_t)dom_weight(category) * 2) / 5;
}

const char *dom_severity(int64_t risk)
{
    if (risk >= 800) {
        return "CRITICAL";
    }
    if (risk >= 600) {
        return "HIGH";
    }
    if (risk >= 400) {
        return "MEDIUM";
    }
    if (risk >= 100) {
        return "LOW";
    }
    return "CLEAN";
}

int dom_auto_quarantine(const Entity *entity)
{
    int hostile = entity->category == CAT_MALWARE ||
                  entity->category == CAT_RANSOMWARE;
    return hostile && entity->risk >= 600;
}

Entity dom_new_entity(const char *id, const char *target, int64_t risk,
                      int category, int64_t size_kb, int status)
{
    Entity entity;
    memset(&entity, 0, sizeof entity);
    copy_text(entity.id, sizeof entity.id, id);
    copy_text(entity.target, sizeof entity.target, target);
    entity.risk = risk;
    entity.category = category;
    entity.size_kb = size_kb;
    entity.status = status;
    return entity;
}

void dom_clone(Entity *dst, const Entity *src)
{
    *dst = *src;
}
