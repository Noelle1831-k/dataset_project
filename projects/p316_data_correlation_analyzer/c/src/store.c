#include "app.h"

int variable_count(const Variable *var) {
    return var->count;
}

int variable_find(const Variable *var, int index) {
    int pos = 0;
    while (pos < var->count) {
        if (var->samples[pos].index == index) {
            return pos;
        }
        pos += 1;
    }
    return -1;
}

static void variable_sort(Variable *var) {
    int pos = 1;
    while (pos < var->count) {
        Sample hold = var->samples[pos];
        int scan = pos - 1;
        while (scan >= 0 && var->samples[scan].index > hold.index) {
            var->samples[scan + 1] = var->samples[scan];
            scan -= 1;
        }
        var->samples[scan + 1] = hold;
        pos += 1;
    }
}

int variable_put(Variable *var, int index, int value) {
    int pos = variable_find(var, index);
    if (pos >= 0) {
        var->samples[pos].value = value;
        return 1;
    }
    if (var->count >= SAMPLE_CAP) {
        return 0;
    }
    var->samples[var->count].index = index;
    var->samples[var->count].value = value;
    var->count += 1;
    variable_sort(var);
    return 1;
}

int variable_drop(Variable *var, int index) {
    int pos = variable_find(var, index);
    if (pos < 0) {
        return 0;
    }
    int scan = pos;
    while (scan + 1 < var->count) {
        var->samples[scan] = var->samples[scan + 1];
        scan += 1;
    }
    var->count -= 1;
    return 1;
}

long long variable_sum(const Variable *var) {
    long long total = 0;
    int pos = 0;
    while (pos < var->count) {
        total += var->samples[pos].value;
        pos += 1;
    }
    return total;
}

long long variable_squares(const Variable *var) {
    long long squares = 0;
    int pos = 0;
    while (pos < var->count) {
        long long value = var->samples[pos].value;
        squares += value * value;
        pos += 1;
    }
    return squares;
}

int variable_mean_milli(const Variable *var) {
    int n = var->count;
    if (n == 0) {
        return 0;
    }
    long long total = variable_sum(var);
    long long magnitude = total < 0 ? -total : total;
    magnitude *= 1000;
    long long rounded = (2 * magnitude + n) / (2 * n);
    if (total < 0) {
        rounded = -rounded;
    }
    return (int)rounded;
}

long long variable_var_num(const Variable *var) {
    long long n = var->count;
    long long total = variable_sum(var);
    return n * variable_squares(var) - total * total;
}

void store_init(Store *store) {
    store->vars = NULL;
    store->count = 0;
    store->cap = 0;
}

void store_free(Store *store) {
    if (store->vars != NULL) {
        free(store->vars);
    }
    store->vars = NULL;
    store->count = 0;
    store->cap = 0;
}

Variable *store_lookup(Store *store, const char *name) {
    int pos = 0;
    while (pos < store->count) {
        if (strcmp(store->vars[pos].name, name) == 0) {
            return &store->vars[pos];
        }
        pos += 1;
    }
    return NULL;
}

int store_create(Store *store, const char *name, const char *group) {
    if (!is_name(name) || !is_name(group)) {
        return 0;
    }
    if (store_lookup(store, name) != NULL) {
        return 0;
    }
    if (store->count >= store->cap) {
        int next = store->cap == 0 ? 4 : store->cap * 2;
        Variable *grown = (Variable *)realloc(store->vars, (size_t)next * sizeof(Variable));
        if (grown == NULL) {
            return 0;
        }
        store->vars = grown;
        store->cap = next;
    }
    Variable *fresh = &store->vars[store->count];
    memset(fresh, 0, sizeof(Variable));
    strncpy(fresh->name, name, NAME_LIMIT);
    fresh->name[NAME_LIMIT] = '\0';
    strncpy(fresh->group, group, NAME_LIMIT);
    fresh->group[NAME_LIMIT] = '\0';
    store->count += 1;
    return 1;
}

static int compare_names(const void *left, const void *right) {
    const Variable *lhs = (const Variable *)left;
    const Variable *rhs = (const Variable *)right;
    return strcmp(lhs->name, rhs->name);
}

Variable *store_ordered(Store *store, int *out_count) {
    *out_count = store->count;
    if (store->count == 0) {
        return NULL;
    }
    Variable *copy = (Variable *)malloc((size_t)store->count * sizeof(Variable));
    if (copy == NULL) {
        *out_count = 0;
        return NULL;
    }
    int pos = 0;
    while (pos < store->count) {
        copy[pos] = store->vars[pos];
        pos += 1;
    }
    qsort(copy, (size_t)store->count, sizeof(Variable), compare_names);
    return copy;
}

int store_total_samples(Store *store) {
    int total = 0;
    int pos = 0;
    while (pos < store->count) {
        total += store->vars[pos].count;
        pos += 1;
    }
    return total;
}

Store store_snapshot(const Store *store) {
    Store copy;
    copy.count = store->count;
    copy.cap = store->count < 4 ? 4 : store->count;
    copy.vars = NULL;
    if (copy.count > 0) {
        copy.vars = (Variable *)malloc((size_t)copy.cap * sizeof(Variable));
        if (copy.vars == NULL) {
            copy.count = 0;
            copy.cap = 0;
            return copy;
        }
        int pos = 0;
        while (pos < copy.count) {
            copy.vars[pos] = store->vars[pos];
            pos += 1;
        }
    }
    return copy;
}

void store_restore(Store *store, Store *snapshot) {
    store_free(store);
    store->vars = snapshot->vars;
    store->count = snapshot->count;
    store->cap = snapshot->cap;
    snapshot->vars = NULL;
    snapshot->count = 0;
    snapshot->cap = 0;
}
