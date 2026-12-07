#include "common.h"

Restaurant *reg_find_restaurant(Repository *repository, const char *rid) {
    int index;
    for (index = 0; index < repository->restaurant_count; ++index) {
        if (strcmp(repository->restaurants[index].rid, rid) == 0) {
            return &repository->restaurants[index];
        }
    }
    return NULL;
}

Dish *reg_find_dish(Repository *repository, const char *did) {
    int index;
    for (index = 0; index < repository->dish_count; ++index) {
        if (strcmp(repository->dishes[index].did, did) == 0) {
            return &repository->dishes[index];
        }
    }
    return NULL;
}

Menu *reg_find_menu(Repository *repository, const char *mid) {
    int index;
    for (index = 0; index < repository->menu_count; ++index) {
        if (strcmp(repository->menus[index].mid, mid) == 0) {
            return &repository->menus[index];
        }
    }
    return NULL;
}

int reg_add_restaurant(Repository *repository, const Restaurant *restaurant) {
    if (repository->restaurant_count >= ME_MAX_RESTAURANTS) {
        return 0;
    }
    repository->restaurants[repository->restaurant_count] = *restaurant;
    repository->restaurant_count += 1;
    return 1;
}

int reg_add_dish(Repository *repository, const Dish *dish) {
    if (repository->dish_count >= ME_MAX_DISHES) {
        return 0;
    }
    repository->dishes[repository->dish_count] = *dish;
    repository->dish_count += 1;
    return 1;
}

int reg_add_menu(Repository *repository, const Menu *menu) {
    if (repository->menu_count >= ME_MAX_MENUS) {
        return 0;
    }
    repository->menus[repository->menu_count] = *menu;
    repository->menu_count += 1;
    return 1;
}

int reg_dish_count_for(const Repository *repository, const char *rid) {
    int index;
    int count = 0;
    for (index = 0; index < repository->dish_count; ++index) {
        if (strcmp(repository->dishes[index].rid, rid) == 0) {
            count += 1;
        }
    }
    return count;
}

void reg_remove_restaurant(Repository *repository, const char *rid) {
    int index;
    for (index = 0; index < repository->restaurant_count; ++index) {
        if (strcmp(repository->restaurants[index].rid, rid) == 0) {
            int dish = 0;
            char removed_rid[ME_ID_MAX];
            strcpy(removed_rid, repository->restaurants[index].rid);
            while (dish < repository->dish_count) {
                if (strcmp(repository->dishes[dish].rid, removed_rid) == 0) {
                    repository->dishes[dish] =
                        repository->dishes[repository->dish_count - 1];
                    repository->dish_count -= 1;
                } else {
                    dish += 1;
                }
            }
            repository->restaurants[index] =
                repository->restaurants[repository->restaurant_count - 1];
            repository->restaurant_count -= 1;
            return;
        }
    }
}

void reg_remove_dish(Repository *repository, const char *did) {
    int index;
    for (index = 0; index < repository->dish_count; ++index) {
        if (strcmp(repository->dishes[index].did, did) == 0) {
            repository->dishes[index] =
                repository->dishes[repository->dish_count - 1];
            repository->dish_count -= 1;
            return;
        }
    }
}

void reg_remove_menu(Repository *repository, const char *mid) {
    int index;
    for (index = 0; index < repository->menu_count; ++index) {
        if (strcmp(repository->menus[index].mid, mid) == 0) {
            repository->menus[index] =
                repository->menus[repository->menu_count - 1];
            repository->menu_count -= 1;
            return;
        }
    }
}

void reg_restore_menu(Repository *repository, const Menu *menu) {
    Menu *existing = reg_find_menu(repository, menu->mid);
    if (existing != NULL) {
        *existing = *menu;
    } else {
        reg_add_menu(repository, menu);
    }
}
