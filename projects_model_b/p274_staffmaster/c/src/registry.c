#include "common.h"

void reg_init(Registry *registry) { registry->head = NULL; registry->count = 0; }

void reg_free(Registry *registry) {
    EmpNode *node = registry->head;
    while (node != NULL) {
        EmpNode *next = node->next;
        free(node);
        node = next;
    }
    registry->head = NULL;
    registry->count = 0;
}

bool reg_add(Registry *registry, const Employee *employee) {
    if (reg_contains(registry, employee->eid)) return false;
    EmpNode *node = (EmpNode *)malloc(sizeof(EmpNode));
    if (node == NULL) return false;
    node->emp = *employee;
    node->next = registry->head;
    registry->head = node;
    registry->count++;
    return true;
}

Employee *reg_get(Registry *registry, const char *eid) {
    for (EmpNode *node = registry->head; node != NULL; node = node->next) {
        if (strcmp(node->emp.eid, eid) == 0) return &node->emp;
    }
    return NULL;
}

bool reg_contains(const Registry *registry, const char *eid) {
    for (const EmpNode *node = registry->head; node != NULL; node = node->next) {
        if (strcmp(node->emp.eid, eid) == 0) return true;
    }
    return false;
}

int reg_count(const Registry *registry) { return registry->count; }

int64_t reg_payroll(const Registry *registry) {
    int64_t total = 0;
    for (const EmpNode *node = registry->head; node != NULL; node = node->next) {
        total += node->emp.salary;
    }
    return total;
}

void reg_clone(const Registry *source, Registry *target) {
    reg_init(target);
    for (const EmpNode *node = source->head; node != NULL; node = node->next) {
        reg_add(target, &node->emp);
    }
}

int reg_risky(const Registry *registry) {
    int count = 0;
    for (const EmpNode *node = registry->head; node != NULL; node = node->next) {
        if (strcmp(dom_status(&node->emp), "AT_RISK") == 0) count++;
    }
    return count;
}

int reg_star(const Registry *registry) {
    int count = 0;
    for (const EmpNode *node = registry->head; node != NULL; node = node->next) {
        if (strcmp(dom_status(&node->emp), "STAR") == 0) count++;
    }
    return count;
}

void snap_free(Snapshot *snapshot) {
    reg_free(&snapshot->registry);
    snapshot->budget = 0;
    snapshot->capacity = 0;
    snapshot->initialized = false;
}
