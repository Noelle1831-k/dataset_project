#include "common.h"

StatusCode dom_build_employee(const char *emp, const char *name, const char *dept,
                              int64_t balance, Employee *employee) {
    StatusCode status = lex_text(emp, 16, employee->emp);
    if (status != ST_OK) return status;
    status = lex_text(name, 20, employee->name);
    if (status != ST_OK) return status;
    status = lex_text(dept, 8, employee->dept);
    if (status != ST_OK) return status;
    employee->balance = balance;
    employee->used = 0;
    return ST_OK;
}

StatusCode dom_build_request(const char *req, const char *emp, const char *start,
                             int64_t days, const char *reason, Request *request) {
    StatusCode status = lex_text(req, 16, request->req);
    if (status != ST_OK) return status;
    status = lex_text(emp, 16, request->emp);
    if (status != ST_OK) return status;
    status = lex_parse_date(start, &request->start_ord);
    if (status != ST_OK) return status;
    status = lex_text(reason, 20, request->reason);
    if (status != ST_OK) return status;
    request->start = strtoll(start, NULL, 10);
    request->days = days;
    strcpy(request->status, "PENDING");
    strcpy(request->manager, "-");
    strcpy(request->note, "-");
    return ST_OK;
}

StatusCode dom_status(const char *value, char *status) {
    size_t length = strlen(value);
    if (length == 0 || length > 12) return ST_BAD_ARG;
    for (size_t i = 0; i < length; ++i) {
        status[i] = (char)toupper((unsigned char)value[i]);
    }
    status[length] = '\0';
    if (strcmp(status, "PENDING") == 0 || strcmp(status, "APPROVED") == 0 ||
        strcmp(status, "REJECTED") == 0 || strcmp(status, "CANCELLED") == 0) {
        return ST_OK;
    }
    return ST_BAD_ARG;
}

StatusCode dom_decision(const char *value, const char **status) {
    size_t length = strlen(value);
    if (length == 0 || length > 12) return ST_BAD_ARG;
    char lower[16];
    for (size_t i = 0; i < length; ++i) {
        lower[i] = (char)tolower((unsigned char)value[i]);
    }
    lower[length] = '\0';
    if (strcmp(lower, "approve") == 0) {
        *status = "APPROVED";
        return ST_OK;
    }
    if (strcmp(lower, "reject") == 0) {
        *status = "REJECTED";
        return ST_OK;
    }
    return ST_BAD_ARG;
}

int64_t dom_request_end(const Request *request) {
    return request->start_ord + request->days - 1;
}

int64_t dom_capacity(const Employee *employee) {
    return employee->balance + employee->used;
}
