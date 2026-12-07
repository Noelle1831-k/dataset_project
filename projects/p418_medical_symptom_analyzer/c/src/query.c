#include "app.h"

static int compare_condition_ptr(const void *left, const void *right) {
    const Condition *a = *(Condition * const *)left;
    const Condition *b = *(Condition * const *)right;
    if (a->severity != b->severity) {
        return b->severity - a->severity;
    }
    return strcmp(a->cond_id, b->cond_id);
}

static void uppercase_copy(const char *source, char *dest) {
    size_t index = 0;
    for (index = 0; source[index] != '\0' && index + 1 < MAX_WORD; index += 1) {
        dest[index] = (char)toupper((unsigned char)source[index]);
    }
    dest[index] = '\0';
}

const char *cmd_list(Store *store, char **args, int nargs) {
    Condition **selected = NULL;
    size_t count = 0;
    size_t index = 0;
    int low = 0;
    int high = 0;
    const char *error = NULL;
    if (nargs == 0) {
        count = store->size;
    } else if (nargs == 2) {
        char marker[MAX_WORD];
        uppercase_copy(args[0], marker);
        if (strcmp(marker, "SYM") == 0) {
            char symptom[MAX_WORD];
            error = parse_word(args[1], symptom);
            if (error != NULL) {
                return error;
            }
            for (index = 0; symptom[index] != '\0'; index += 1) {
                symptom[index] = (char)tolower((unsigned char)symptom[index]);
            }
            for (index = 0; index < store->size; index += 1) {
                int item = 0;
                for (item = 0; item < store->conditions[index].symptom_count; item += 1) {
                    if (strcmp(store->conditions[index].symptoms[item], symptom) == 0) {
                        count += 1;
                        break;
                    }
                }
            }
        } else {
            error = parse_severity(args[0], &low);
            if (error != NULL) {
                return error;
            }
            error = parse_severity(args[1], &high);
            if (error != NULL) {
                return error;
            }
            if (low > high) {
                return "RANGE";
            }
            for (index = 0; index < store->size; index += 1) {
                if (store->conditions[index].severity >= low &&
                    store->conditions[index].severity <= high) {
                    count += 1;
                }
            }
        }
    } else {
        return "SYNTAX";
    }
    if (count > 0) {
        selected = malloc(count * sizeof(Condition *));
        if (selected == NULL) {
            return "ARG";
        }
    }
    count = 0;
    if (nargs == 0) {
        for (index = 0; index < store->size; index += 1) {
            selected[count++] = &store->conditions[index];
        }
    } else {
        char marker[MAX_WORD];
        uppercase_copy(args[0], marker);
        if (strcmp(marker, "SYM") == 0) {
            char symptom[MAX_WORD];
            parse_word(args[1], symptom);
            for (index = 0; symptom[index] != '\0'; index += 1) {
                symptom[index] = (char)tolower((unsigned char)symptom[index]);
            }
            for (index = 0; index < store->size; index += 1) {
                int item = 0;
                for (item = 0; item < store->conditions[index].symptom_count; item += 1) {
                    if (strcmp(store->conditions[index].symptoms[item], symptom) == 0) {
                        selected[count++] = &store->conditions[index];
                        break;
                    }
                }
            }
        } else {
            for (index = 0; index < store->size; index += 1) {
                if (store->conditions[index].severity >= low &&
                    store->conditions[index].severity <= high) {
                    selected[count++] = &store->conditions[index];
                }
            }
        }
    }
    qsort(selected, count, sizeof(Condition *), compare_condition_ptr);
    for (index = 0; index < count; index += 1) {
        const Condition *condition = selected[index];
        printf("COND %s %s %d %d ", condition->cond_id, condition->name,
               condition->severity, condition->cost);
        for (int item = 0; item < condition->symptom_count; item += 1) {
            if (item > 0) {
                printf(",");
            }
            printf("%s", condition->symptoms[item]);
        }
        printf("\n");
    }
    printf("END %zu\n", count);
    free(selected);
    return NULL;
}
