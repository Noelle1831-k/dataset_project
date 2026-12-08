#include "common.h"

static const char *FIELD_NAMES[DOM_FIELD_COUNT] = {
    "complexity", "duplication", "coverage", "style"
};

const char *dom_field_name(int index) {
    if (index < 0 || index >= DOM_FIELD_COUNT) {
        return NULL;
    }
    return FIELD_NAMES[index];
}

int dom_field_index(const char *field_name) {
    for (int index = 0; index < DOM_FIELD_COUNT; ++index) {
        if (strcmp(field_name, FIELD_NAMES[index]) == 0) {
            return index;
        }
    }
    return -1;
}

int dom_field_limits(const char *field_name, int64_t *minimum, int64_t *maximum) {
    int index = dom_field_index(field_name);
    if (index < 0) {
        return 0;
    }
    *minimum = 0;
    *maximum = index == 0 ? 1000 : 10000;
    return 1;
}

int dom_in_bounds(const char *field_name, int64_t value) {
    int64_t minimum = 0;
    int64_t maximum = 0;
    return dom_field_limits(field_name, &minimum, &maximum) &&
           value >= minimum && value <= maximum;
}

int64_t dom_field_value(const Project *project, const char *field_name) {
    int index = dom_field_index(field_name);
    if (index == 0) {
        return project->complexity;
    }
    if (index == 1) {
        return project->duplication;
    }
    if (index == 2) {
        return project->coverage;
    }
    return project->style;
}

void dom_set_field(Project *project, const char *field_name, int64_t value) {
    int index = dom_field_index(field_name);
    if (index == 0) {
        project->complexity = value;
    } else if (index == 1) {
        project->duplication = value;
    } else if (index == 2) {
        project->coverage = value;
    } else if (index == 3) {
        project->style = value;
    }
}

void dom_build_project(Project *project, const char *id, const int64_t values[DOM_FIELD_COUNT]) {
    memset(project, 0, sizeof(*project));
    snprintf(project->id, sizeof(project->id), "%s", id);
    project->complexity = values[0];
    project->duplication = values[1];
    project->coverage = values[2];
    project->style = values[3];
}
