#include "app.h"

static int compare_crop_views(const void *left_ptr, const void *right_ptr) {
    const CropView *left = (const CropView *)left_ptr;
    const CropView *right = (const CropView *)right_ptr;
    if (left->value != right->value) {
        return left->value > right->value ? -1 : 1;
    }
    if (left->id != right->id) {
        return left->id < right->id ? -1 : 1;
    }
    return 0;
}

static int compare_good_views(const void *left_ptr, const void *right_ptr) {
    const GoodView *left = (const GoodView *)left_ptr;
    const GoodView *right = (const GoodView *)right_ptr;
    if (left->value != right->value) {
        return left->value > right->value ? -1 : 1;
    }
    return strcmp(left->name, right->name);
}

void sort_crop_views(CropView *items, int count) {
    qsort(items, (size_t)count, sizeof(CropView), compare_crop_views);
}

void sort_good_views(GoodView *items, int count) {
    qsort(items, (size_t)count, sizeof(GoodView), compare_good_views);
}

const Crop *best_crop(const Farm *farm, long long *value) {
    if (farm->crop_count == 0) {
        return NULL;
    }
    const Crop *choice = NULL;
    long long choice_value = -1;
    for (int i = 0; i < farm->crop_count; i += 1) {
        const Crop *crop = &farm->crops[i];
        long long current = crop_value(farm, crop);
        if (current > choice_value) {
            choice = crop;
            choice_value = current;
        } else if (current == choice_value && choice != NULL && crop->id < choice->id) {
            choice = crop;
        }
    }
    *value = choice_value;
    return choice;
}

int top_good(const Farm *farm, long long *qty, long long *value) {
    int choice = -1;
    long long choice_value = -1;
    for (int good = 0; good < NUM_GOODS; good += 1) {
        long long current = farm->stock[good] * market_price(farm, good);
        if (current > choice_value) {
            choice = good;
            choice_value = current;
        } else if (current == choice_value && choice >= 0) {
            if (strcmp(GOOD_NAMES[good], GOOD_NAMES[choice]) < 0) {
                choice = good;
            }
        }
    }
    if (choice < 0 || farm->stock[choice] <= 0) {
        return -1;
    }
    *qty = farm->stock[choice];
    *value = choice_value;
    return choice;
}

int rank_lines(const Farm *farm, char lines[][160], int max_lines) {
    int count = 0;
    long long value = 0;
    const Crop *crop = best_crop(farm, &value);
    if (max_lines < 2) {
        return 0;
    }
    if (crop == NULL) {
        snprintf(lines[count], 160, "BEST CROP NONE");
    } else {
        snprintf(lines[count], 160, "BEST CROP kind=%s id=%d value=%lld",
                 CROP_NAMES[crop->kind], crop->id, value);
    }
    count += 1;
    long long qty = 0;
    int good = top_good(farm, &qty, &value);
    if (good < 0) {
        snprintf(lines[count], 160, "BEST GOOD NONE");
    } else {
        snprintf(lines[count], 160, "BEST GOOD name=%s qty=%lld value=%lld",
                 GOOD_NAMES[good], qty, value);
    }
    return count + 1;
}
