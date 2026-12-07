#include "app.h"

static int compare_animals(const void *left_ptr, const void *right_ptr) {
    const Animal *left = (const Animal *)left_ptr;
    const Animal *right = (const Animal *)right_ptr;
    if (left->id < right->id) {
        return -1;
    }
    if (left->id > right->id) {
        return 1;
    }
    return 0;
}

void query_crops(const Farm *farm, const char *mode) {
    CropView items[MAX_CROPS];
    int count = 0;
    for (int i = 0; i < farm->crop_count; i += 1) {
        const Crop *crop = &farm->crops[i];
        const char *status = growth_label(crop);
        if (mode[0] != '\0' && strcmp(mode, status) != 0) {
            continue;
        }
        CropView *view = &items[count];
        view->id = crop->id;
        view->kind = crop->kind;
        view->qty = crop->qty;
        view->age = crop->age;
        view->grow = CROP_GROW[crop->kind];
        view->value = crop_value(farm, crop);
        strcpy(view->status, status);
        count += 1;
    }
    if (count == 0) {
        printf("CROPS EMPTY\n");
        return;
    }
    sort_crop_views(items, count);
    for (int i = 0; i < count; i += 1) {
        const CropView *item = &items[i];
        printf("CROP id=%d kind=%s qty=%lld age=%lld grow=%lld value=%lld status=%s\n",
               item->id, CROP_NAMES[item->kind], item->qty, item->age,
               item->grow, item->value, item->status);
    }
}

void query_animals(const Farm *farm, const char *mode) {
    Animal items[MAX_ANIMALS];
    int count = 0;
    for (int i = 0; i < farm->animal_count; i += 1) {
        const Animal *animal = &farm->animals[i];
        const char *status = animal->age >= ANIMAL_MATURE[animal->kind]
            ? "PRODUCING" : "YOUNG";
        if (mode[0] != '\0' && strcmp(mode, status) != 0) {
            continue;
        }
        items[count] = *animal;
        count += 1;
    }
    if (count == 0) {
        printf("ANIMALS EMPTY\n");
        return;
    }
    qsort(items, (size_t)count, sizeof(Animal), compare_animals);
    for (int i = 0; i < count; i += 1) {
        const Animal *item = &items[i];
        int kind = item->kind;
        const char *status = item->age >= ANIMAL_MATURE[kind]
            ? "PRODUCING" : "YOUNG";
        printf("ANIMAL id=%d kind=%s qty=%lld age=%lld mature=%lld interval=%lld product=%s status=%s\n",
               item->id, ANIMAL_NAMES[kind], item->qty, item->age,
               ANIMAL_MATURE[kind], ANIMAL_INTERVAL[kind],
               GOOD_NAMES[ANIMAL_PRODUCT[kind]], status);
    }
}

void query_inventory(const Farm *farm) {
    GoodView items[MAX_GOODS];
    int count = 0;
    for (int good = 0; good < NUM_GOODS; good += 1) {
        long long qty = farm->stock[good];
        if (qty <= 0) {
            continue;
        }
        GoodView *view = &items[count];
        strcpy(view->name, GOOD_NAMES[good]);
        view->qty = qty;
        view->price = market_price(farm, good);
        view->value = qty * view->price;
        count += 1;
    }
    if (count == 0) {
        printf("INVENTORY EMPTY\n");
        return;
    }
    sort_good_views(items, count);
    for (int i = 0; i < count; i += 1) {
        const GoodView *item = &items[i];
        printf("GOOD name=%s qty=%lld price=%lld value=%lld\n",
               item->name, item->qty, item->price, item->value);
    }
}

void query_market(const Farm *farm) {
    for (int good = 0; good < NUM_GOODS; good += 1) {
        printf("MARKET %s price=%lld demand=%lld\n",
               GOOD_NAMES[good], market_price(farm, good), demand_basis(farm, good));
    }
}
