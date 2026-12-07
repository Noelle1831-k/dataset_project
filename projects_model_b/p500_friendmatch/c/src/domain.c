#include "common.h"
int dom_set_text(char *dst, size_t cap, const char *src) {
    size_t size = strlen(src);
    if (size >= cap) return 0;
    memcpy(dst, src, size + 1);
    return 1;
}
int dom_build_profile(Profile *out, const char *pid, int age, const char *city, const StringList *list) {
    size_t size = strlen(pid);
    if (size < 2 || size > 12) return ST_BAD_ARG;
    if (age < FM_MIN_AGE || age > FM_MAX_AGE) return ST_BAD_ARG;
    if (strlen(city) < 2 || strlen(city) > 12) return ST_BAD_ARG;
    if (list->count < 1 || list->count > FM_MAX_INTERESTS) return ST_BAD_ARG;
    if (!dom_set_text(out->pid, FM_MAX_PID, pid)) return ST_BAD_ARG;
    if (!dom_set_text(out->city, FM_MAX_WORD, city)) return ST_BAD_ARG;
    out->age = age;
    out->interest_count = list->count;
    for (int index = 0; index < list->count; index++) {
        if (!dom_set_text(out->interests[index], FM_MAX_WORD, list->items[index])) return ST_BAD_ARG;
    }
    memcpy(out->status, "ACTIVE", 7);
    return ST_OK;
}
int dom_shared_count(const Profile *left, const Profile *right) {
    int shared = 0;
    for (int i = 0; i < left->interest_count; i++) {
        for (int j = 0; j < right->interest_count; j++) {
            if (strcmp(left->interests[i], right->interests[j]) == 0) {
                shared++;
                break;
            }
        }
    }
    return shared;
}
int dom_compatibility(const Profile *left, const Profile *right, int *shared) {
    int common = dom_shared_count(left, right);
    int union_size = left->interest_count + right->interest_count - common;
    int interest_bp = union_size == 0 ? 0 : (10000 * common) / union_size;
    int gap = left->age > right->age ? left->age - right->age : right->age - left->age;
    int age_component = 3000 - 150 * gap;
    if (age_component < 0) age_component = 0;
    int city_component = strcmp(left->city, right->city) == 0 ? 1000 : 0;
    *shared = common;
    return (interest_bp * 60) / 100 + age_component + city_component;
}
