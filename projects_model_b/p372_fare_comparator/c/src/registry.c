#include "common.h"

Provider *reg_find(Registry *reg, const char *ident) {
    int i;
    for (i = 0; i < reg->provider_count; ++i) {
        if (strcmp(reg->providers[i].ident, ident) == 0) {
            return &reg->providers[i];
        }
    }
    return NULL;
}

int reg_index(Registry *reg, const char *ident) {
    int i;
    for (i = 0; i < reg->provider_count; ++i) {
        if (strcmp(reg->providers[i].ident, ident) == 0) {
            return i;
        }
    }
    return reg->provider_count;
}

void reg_add_provider(Registry *reg, const Provider *provider) {
    if (reg->provider_count < MAX_PROVIDERS) {
        reg->providers[reg->provider_count] = *provider;
        reg->provider_count += 1;
    }
}

void reg_remove_at(Registry *reg, int index) {
    int i;
    if (index < 0 || index >= reg->provider_count) {
        return;
    }
    for (i = index; i + 1 < reg->provider_count; ++i) {
        reg->providers[i] = reg->providers[i + 1];
    }
    reg->provider_count -= 1;
}

void reg_add_quote(Registry *reg, const Quote *quote) {
    if (reg->quote_count < MAX_QUOTES) {
        reg->quotes[reg->quote_count] = *quote;
        reg->quote_count += 1;
    }
}

int reg_provider_count(const Registry *reg) {
    return reg->provider_count;
}

int reg_quote_count(const Registry *reg) {
    return reg->quote_count;
}
