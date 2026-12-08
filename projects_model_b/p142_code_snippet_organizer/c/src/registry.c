#include "common.h"

static int reg_slot(const Registry *reg, const char *id)
{
    for (int index = 0; index < REGISTRY_MAX; index++) {
        if (reg->items[index].used && strcmp(reg->items[index].id, id) == 0) {
            return index;
        }
    }
    return -1;
}

static void reg_bump(Registry *reg, const char *lang)
{
    int position = reg->lang_total;
    for (int index = 0; index < reg->lang_total; index++) {
        if (strcmp(reg->lang_names[index], lang) == 0) {
            reg->lang_counts[index]++;
            return;
        }
    }
    if (reg->lang_total >= LANGS_TOTAL) {
        return;
    }
    while (position > 0 && strcmp(reg->lang_names[position - 1], lang) > 0) {
        snprintf(reg->lang_names[position], LANG_NAME_MAX + 1, "%s", reg->lang_names[position - 1]);
        reg->lang_counts[position] = reg->lang_counts[position - 1];
        position--;
    }
    snprintf(reg->lang_names[position], LANG_NAME_MAX + 1, "%s", lang);
    reg->lang_counts[position] = 1;
    reg->lang_total++;
}

static void reg_release(Registry *reg, const char *lang)
{
    for (int index = 0; index < reg->lang_total; index++) {
        if (strcmp(reg->lang_names[index], lang) != 0) {
            continue;
        }
        reg->lang_counts[index]--;
        if (reg->lang_counts[index] > 0) {
            return;
        }
        for (int slot = index; slot + 1 < reg->lang_total; slot++) {
            snprintf(reg->lang_names[slot], LANG_NAME_MAX + 1, "%s", reg->lang_names[slot + 1]);
            reg->lang_counts[slot] = reg->lang_counts[slot + 1];
        }
        reg->lang_total--;
        return;
    }
}

void reg_init(Registry *reg)
{
    memset(reg, 0, sizeof(*reg));
}

int reg_fetch(const Registry *reg, const char *id, Snippet *out)
{
    int slot = reg_slot(reg, id);
    if (slot < 0) {
        return 0;
    }
    *out = reg->items[slot];
    return 1;
}

int reg_put(Registry *reg, const Snippet *snip)
{
    int slot = reg_slot(reg, snip->id);
    if (slot >= 0) {
        reg_release(reg, reg->items[slot].lang);
        reg->items[slot] = *snip;
        reg->items[slot].used = 1;
        reg_bump(reg, snip->lang);
        return 0;
    }
    for (int index = 0; index < REGISTRY_MAX; index++) {
        if (!reg->items[index].used) {
            reg->items[index] = *snip;
            reg->items[index].used = 1;
            reg->count++;
            reg_bump(reg, snip->lang);
            return 1;
        }
    }
    return -1;
}

int reg_remove(Registry *reg, const char *id)
{
    int slot = reg_slot(reg, id);
    if (slot < 0) {
        return 0;
    }
    reg_release(reg, reg->items[slot].lang);
    memset(&reg->items[slot], 0, sizeof(reg->items[slot]));
    reg->items[slot].used = 0;
    reg->count--;
    return 1;
}

int reg_count(const Registry *reg)
{
    return reg->count;
}
