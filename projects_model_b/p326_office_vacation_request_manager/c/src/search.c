#include "common.h"

static int text_compare(const char *left, const char *right) {
    int result = strcmp(left, right);
    if (result < 0) return -1;
    if (result > 0) return 1;
    return 0;
}

static bool request_before(const Request *left, const Request *right, const char *mode) {
    if (strcmp(mode, "req") == 0) return text_compare(left->req, right->req) < 0;
    if (strcmp(mode, "days") == 0) {
        if (left->days != right->days) return left->days > right->days;
        return text_compare(left->req, right->req) < 0;
    }
    if (strcmp(mode, "emp") == 0) {
        int by_emp = text_compare(left->emp, right->emp);
        if (by_emp != 0) return by_emp < 0;
        return text_compare(left->req, right->req) < 0;
    }
    if (left->start_ord != right->start_ord) return left->start_ord < right->start_ord;
    return text_compare(left->req, right->req) < 0;
}

StatusCode srch_filter(const Registry *registry, const Args *args) {
    static const char *optional[] = {"req", "emp", "status", "dept", "sort"};
    StatusCode status = lex_require(args, NULL, 0, optional, 5);
    if (status != ST_OK) return status;
    char wanted_status[16] = "";
    if (arg_get(args, "status") != NULL) {
        status = dom_status(arg_get(args, "status"), wanted_status);
        if (status != ST_OK) return status;
    }
    const char *mode = arg_get(args, "sort");
    if (mode == NULL) mode = "start";
    if (strcmp(mode, "start") != 0 && strcmp(mode, "req") != 0 &&
        strcmp(mode, "days") != 0 && strcmp(mode, "emp") != 0) {
        return ST_BAD_ARG;
    }
    const char *wanted_req = arg_get(args, "req");
    const char *wanted_emp = arg_get(args, "emp");
    const char *wanted_dept = arg_get(args, "dept");
    const Request *selected[MAX_REQUESTS];
    size_t count = 0;
    for (size_t i = 0; i < registry->request_count; ++i) {
        const Request *item = &registry->requests[i];
        if (wanted_req != NULL && strcmp(item->req, wanted_req) != 0) continue;
        if (wanted_emp != NULL && strcmp(item->emp, wanted_emp) != 0) continue;
        if (wanted_status[0] != '\0' && strcmp(item->status, wanted_status) != 0) continue;
        if (wanted_dept != NULL) {
            Employee *person = reg_find_employee((Registry *)registry, item->emp);
            if (person == NULL || strcmp(person->dept, wanted_dept) != 0) continue;
        }
        selected[count++] = item;
    }
    for (size_t i = 1; i < count; ++i) {
        const Request *key = selected[i];
        size_t j = i;
        while (j > 0 && request_before(key, selected[j - 1], mode)) {
            selected[j] = selected[j - 1];
            j--;
        }
        selected[j] = key;
    }
    printf("OK FILTER count=%zu\n", count);
    for (size_t i = 0; i < count; ++i) {
        const Request *item = selected[i];
        printf("ROW req=%s emp=%s start=%" PRId64 " days=%" PRId64
               " status=%s reason=%s\n", item->req, item->emp, item->start,
               item->days, item->status, item->reason);
    }
    return ST_OK;
}
