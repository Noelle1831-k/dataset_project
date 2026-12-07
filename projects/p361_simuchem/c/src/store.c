#include "app.h"

void store_init(Store *st) {
    st->species_count = 0;
    st->run_count = 0;
    st->next_run_id = 1;
}

void store_reset(Store *st) {
    store_init(st);
}

Species *get_species(Store *st, const char *sid) {
    int i = 0;
    while (i < st->species_count) {
        if (strcmp(st->species[i].sid, sid) == 0) {
            return &st->species[i];
        }
        i += 1;
    }
    return NULL;
}

bool can_add_species(Store *st, const char *sid) {
    if (get_species(st, sid) != NULL) {
        return true;
    }
    return st->species_count < MAX_SPECIES;
}

bool put_species(Store *st, const Species *sp) {
    int i = 0;
    while (i < st->species_count) {
        if (strcmp(st->species[i].sid, sp->sid) == 0) {
            st->species[i] = *sp;
            return true;
        }
        i += 1;
    }
    if (st->species_count >= MAX_SPECIES) {
        return false;
    }
    st->species[st->species_count] = *sp;
    st->species_count += 1;
    return false;
}

bool remove_species(Store *st, const char *sid) {
    int i = 0;
    while (i < st->species_count) {
        if (strcmp(st->species[i].sid, sid) == 0) {
            int j = i;
            while (j + 1 < st->species_count) {
                st->species[j] = st->species[j + 1];
                j += 1;
            }
            st->species_count -= 1;
            return true;
        }
        i += 1;
    }
    return false;
}

bool add_run(Store *st, const RunRecord *rec) {
    if (st->run_count >= MAX_RUNS) {
        return false;
    }
    st->runs[st->run_count] = *rec;
    st->run_count += 1;
    if (rec->run_id >= st->next_run_id) {
        st->next_run_id = rec->run_id + 1;
    }
    return true;
}

RunRecord *find_run(Store *st, int run_id) {
    int i = 0;
    while (i < st->run_count) {
        if (st->runs[i].run_id == run_id) {
            return &st->runs[i];
        }
        i += 1;
    }
    return NULL;
}

bool pop_run(Store *st, RunRecord *out) {
    if (st->run_count == 0) {
        return false;
    }
    *out = st->runs[st->run_count - 1];
    st->run_count -= 1;
    return true;
}
