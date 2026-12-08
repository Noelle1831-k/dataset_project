#include "common.h"

void reg_reset(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

int reg_find_staff(const Registry *reg, const char *id) {
    int index;
    for (index = 0; index < reg->staff_n; ++index) {
        if (strcmp(reg->staff[index].id, id) == 0) return index;
    }
    return -1;
}

int reg_find_menu(const Registry *reg, const char *id) {
    int index;
    for (index = 0; index < reg->menu_n; ++index) {
        if (strcmp(reg->menu[index].id, id) == 0) return index;
    }
    return -1;
}

StatusCode reg_add_staff(Registry *reg, const char *id, int64_t skill, int64_t wage) {
    Staff item;
    StatusCode status;
    if (reg_find_staff(reg, id) >= 0) return ST_DUPLICATE;
    if (reg->staff_n >= MAX_STAFF) return ST_RANGE;
    status = dom_make_staff(&item, id, skill, wage);
    if (status != ST_OK) return status;
    reg->staff[reg->staff_n++] = item;
    return ST_OK;
}

StatusCode reg_add_menu(Registry *reg, const char *id, int64_t price, int64_t cost, int64_t quality) {
    MenuItem item;
    StatusCode status;
    if (reg_find_menu(reg, id) >= 0) return ST_DUPLICATE;
    if (reg->menu_n >= MAX_MENU) return ST_RANGE;
    status = dom_make_menu(&item, id, price, cost, quality);
    if (status != ST_OK) return status;
    reg->menu[reg->menu_n++] = item;
    return ST_OK;
}

StatusCode reg_remove_staff(Registry *reg, const char *id) {
    int index = reg_find_staff(reg, id);
    if (index < 0) return ST_NOT_FOUND;
    memmove(&reg->staff[index], &reg->staff[index + 1],
            sizeof(Staff) * (size_t)(reg->staff_n - index - 1));
    --reg->staff_n;
    return ST_OK;
}

StatusCode reg_remove_menu(Registry *reg, const char *id) {
    int index = reg_find_menu(reg, id);
    if (index < 0) return ST_NOT_FOUND;
    memmove(&reg->menu[index], &reg->menu[index + 1],
            sizeof(MenuItem) * (size_t)(reg->menu_n - index - 1));
    --reg->menu_n;
    return ST_OK;
}

int64_t reg_wages(const Registry *reg) {
    int index;
    int64_t total = 0;
    for (index = 0; index < reg->staff_n; ++index) total += reg->staff[index].wage;
    return total;
}

int64_t reg_skill_total(const Registry *reg) {
    int index;
    int64_t total = 0;
    for (index = 0; index < reg->staff_n; ++index) total += reg->staff[index].skill;
    return total;
}
