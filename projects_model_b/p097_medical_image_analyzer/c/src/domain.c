#include "common.h"

const char *const DOM_MODALITIES[4] = {"CT", "MR", "XR", "US"};
const char *const DOM_REGIONS[5] = {"HEAD", "CHEST", "ABDOMEN", "PELVIS", "SPINE"};
const char *const DOM_TYPES[5] = {"NODULE", "MASS", "CALC", "FRACTURE", "OPACITY"};

int dom_in_list(const char *value, const char *const *items, int count) {
    if (value == NULL) {
        return 0;
    }
    for (int index = 0; index < count; index++) {
        if (strcmp(value, items[index]) == 0) {
            return 1;
        }
    }
    return 0;
}

Study dom_make_study(const char *ident, const char *modality,
                     const char *region, int64_t quality) {
    Study study;
    memset(&study, 0, sizeof(study));
    snprintf(study.ident, sizeof(study.ident), "%s", ident);
    snprintf(study.modality, sizeof(study.modality), "%s", modality);
    snprintf(study.region, sizeof(study.region), "%s", region);
    study.quality = quality;
    study.lesion_count = 0;
    study.analyzed = false;
    return study;
}

int64_t dom_lesion_points(const Lesion *lesion) {
    int64_t capped = lesion->size < 100 ? lesion->size : 100;
    return (lesion->confidence * (100 + capped)) / 1000;
}

int64_t dom_score(const Study *study) {
    int64_t total = 0;
    for (int index = 0; index < study->lesion_count; index++) {
        total += dom_lesion_points(&study->lesions[index]);
    }
    return total > 9999 ? 9999 : total;
}

const char *dom_grade(int64_t score) {
    if (score == 0) {
        return "NORMAL";
    }
    if (score <= 250) {
        return "LOW";
    }
    if (score <= 750) {
        return "MODERATE";
    }
    if (score <= 1500) {
        return "HIGH";
    }
    return "CRITICAL";
}

const char *dom_status(const Study *study) {
    return study->analyzed ? "ANALYZED" : "REGISTERED";
}

void dom_alerts(const Study *study, char *out, size_t capacity) {
    int64_t score = dom_score(study);
    bool priority = false;
    for (int index = 0; index < study->lesion_count; index++) {
        const Lesion *lesion = &study->lesions[index];
        if (lesion->confidence >= 9000 && lesion->size >= 20) {
            priority = true;
        }
    }
    out[0] = '\0';
    if (priority) {
        snprintf(out, capacity, "PRIORITY");
    }
    if (score >= 1500) {
        size_t used = strlen(out);
        snprintf(out + used, capacity - used, "%sHIGH_BURDEN",
                 used > 0 ? "|" : "");
    }
    if (strcmp(dom_grade(score), "CRITICAL") == 0) {
        size_t used = strlen(out);
        snprintf(out + used, capacity - used, "%sCRITICAL",
                 used > 0 ? "|" : "");
    }
    if (study->quality < 50) {
        size_t used = strlen(out);
        snprintf(out + used, capacity - used, "%sLOW_QUALITY",
                 used > 0 ? "|" : "");
    }
    if (out[0] == '\0') {
        snprintf(out, capacity, "NONE");
    }
}
