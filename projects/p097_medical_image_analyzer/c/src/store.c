#include "app.h"

void lesion_recompute(Lesion *lesion) {
    lesion->sev_bp = severity_bp(lesion->area, lesion->contrast, lesion->margin, lesion->count);
    lesion->malignant = is_malignant(lesion->area, lesion->contrast, lesion->margin);
}

void lesion_snapshot(const Lesion *lesion, Lesion *out) {
    memcpy(out, lesion, sizeof(Lesion));
}

void store_reset(Store *store) {
    store->study_count = 0;
    store->lesion_count = 0;
    store->undo_count = 0;
}

Study *find_study(Store *store, const char *sid) {
    int i = 0;
    while (i < store->study_count) {
        if (strcmp(store->studies[i].sid, sid) == 0) {
            return &store->studies[i];
        }
        i += 1;
    }
    return NULL;
}

Lesion *find_lesion(Store *store, const char *lid) {
    int i = 0;
    while (i < store->lesion_count) {
        if (strcmp(store->lesions[i].lid, lid) == 0) {
            return &store->lesions[i];
        }
        i += 1;
    }
    return NULL;
}

int add_study(Store *store, const char *sid, const char *modality, int age, const char *region) {
    Study *study;
    if (store->study_count >= MAX_STUDIES) {
        return 0;
    }
    study = &store->studies[store->study_count];
    copy_id(study->sid, sid);
    copy_id(study->modality, modality);
    study->age = age;
    copy_id(study->region, region);
    study->lesion_count = 0;
    store->study_count += 1;
    return 1;
}

int add_lesion(Store *store, const char *lid, const char *sid) {
    Lesion *slot;
    Study *parent;
    if (store->lesion_count >= MAX_LESIONS) {
        return 0;
    }
    slot = &store->lesions[store->lesion_count];
    copy_id(slot->lid, lid);
    copy_id(slot->sid, sid);
    store->lesion_count += 1;
    parent = find_study(store, sid);
    if (parent != NULL && parent->lesion_count < STORE_LESIONS_PER_STUDY) {
        copy_id(parent->lesions[parent->lesion_count], lid);
        parent->lesion_count += 1;
    }
    return 1;
}

int remove_lesion(Store *store, const char *lid) {
    int i = 0;
    int j = 0;
    Study *parent = NULL;
    while (i < store->lesion_count) {
        if (strcmp(store->lesions[i].lid, lid) == 0) {
            break;
        }
        i += 1;
    }
    if (i >= store->lesion_count) {
        return 0;
    }
    parent = find_study(store, store->lesions[i].sid);
    for (j = i; j + 1 < store->lesion_count; j++) {
        store->lesions[j] = store->lesions[j + 1];
    }
    store->lesion_count -= 1;
    if (parent != NULL) {
        for (j = 0; j < parent->lesion_count; j++) {
            if (strcmp(parent->lesions[j], lid) == 0) {
                int m = j;
                while (m + 1 < parent->lesion_count) {
                    memcpy(parent->lesions[m], parent->lesions[m + 1], ID_MAX);
                    m += 1;
                }
                parent->lesion_count -= 1;
                break;
            }
        }
    }
    return 1;
}

int lesions_of(Store *store, const char *sid, Lesion **out, int cap) {
    Study *parent = find_study(store, sid);
    int total = 0;
    int i = 0;
    if (parent == NULL) {
        return 0;
    }
    while (i < parent->lesion_count && total < cap) {
        Lesion *lesion = find_lesion(store, parent->lesions[i]);
        if (lesion != NULL) {
            out[total] = lesion;
            total += 1;
        }
        i += 1;
    }
    return total;
}

static int id_order(const Lesion *a, const Lesion *b) {
    return strcmp(a->lid, b->lid);
}

int all_lesions(Store *store, Lesion **out, int cap) {
    int total = 0;
    int i = 0;
    while (i < store->lesion_count && total < cap) {
        out[total] = &store->lesions[i];
        total += 1;
        i += 1;
    }
    for (i = 0; i < total; i++) {
        int j = i + 1;
        while (j < total) {
            if (id_order(out[j], out[i]) < 0) {
                Lesion *tmp = out[j];
                out[j] = out[i];
                out[i] = tmp;
            }
            j += 1;
        }
    }
    return total;
}
