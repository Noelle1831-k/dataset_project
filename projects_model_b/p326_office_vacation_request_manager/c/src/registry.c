#include "common.h"

StatusCode reg_add_employee(Registry *registry, const Employee *employee) {
    if (registry->employee_count >= MAX_EMPLOYEES) return ST_LIMIT;
    for (size_t i = 0; i < registry->employee_count; ++i) {
        if (strcmp(registry->employees[i].emp, employee->emp) == 0) return ST_DUP;
    }
    registry->employees[registry->employee_count] = *employee;
    registry->employee_count++;
    return ST_OK;
}

StatusCode reg_add_request(Registry *registry, const Request *request) {
    if (registry->request_count >= MAX_REQUESTS) return ST_LIMIT;
    for (size_t i = 0; i < registry->request_count; ++i) {
        if (strcmp(registry->requests[i].req, request->req) == 0) return ST_DUP;
    }
    registry->requests[registry->request_count] = *request;
    registry->request_count++;
    return ST_OK;
}

Employee *reg_find_employee(Registry *registry, const char *emp) {
    for (size_t i = 0; i < registry->employee_count; ++i) {
        if (strcmp(registry->employees[i].emp, emp) == 0) {
            return &registry->employees[i];
        }
    }
    return NULL;
}

Request *reg_find_request(Registry *registry, const char *req) {
    for (size_t i = 0; i < registry->request_count; ++i) {
        if (strcmp(registry->requests[i].req, req) == 0) {
            return &registry->requests[i];
        }
    }
    return NULL;
}

void reg_counts(const Registry *registry, int64_t counts[4]) {
    counts[0] = 0;
    counts[1] = 0;
    counts[2] = 0;
    counts[3] = 0;
    for (size_t i = 0; i < registry->request_count; ++i) {
        const char *status = registry->requests[i].status;
        if (strcmp(status, "PENDING") == 0) counts[0]++;
        else if (strcmp(status, "APPROVED") == 0) counts[1]++;
        else if (strcmp(status, "REJECTED") == 0) counts[2]++;
        else counts[3]++;
    }
}
