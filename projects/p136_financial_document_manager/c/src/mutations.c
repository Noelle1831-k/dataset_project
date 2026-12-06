#include "app.h"

const char *add_document(Store *store, History *history, char **args, int nargs) {
    int amount = 0;
    int due = 0;
    DocType dtype = TYPE_INVOICE;
    Document doc;
    if (nargs != 5) {
        return "ERR SYNTAX";
    }
    if (!valid_id(args[0])) {
        return "ERR ARG";
    }
    if (!parse_type(args[1], &dtype)) {
        return "ERR ARG";
    }
    if (!valid_amount(args[2], &amount)) {
        return "ERR ARG";
    }
    if (!valid_date(args[3])) {
        return "ERR ARG";
    }
    if (!valid_tag(args[4])) {
        return "ERR ARG";
    }
    if (store_contains(store, args[0])) {
        return "ERR DUP";
    }
    if (!parse_int(args[3], &due)) {
        return "ERR ARG";
    }
    history_record(history, store, "ADD", args[0]);
    strcpy(doc.id, args[0]);
    doc.dtype = dtype;
    doc.amount = amount;
    doc.due = due;
    strcpy(doc.tag, args[4]);
    if (!store_add(store, &doc)) {
        return "ERR ARG";
    }
    return NULL;
}

const char *update_document(Store *store, History *history, char **args, int nargs) {
    int amount = 0;
    int due = 0;
    Document *doc = NULL;
    if (nargs != 4) {
        return "ERR SYNTAX";
    }
    if (!valid_id(args[0])) {
        return "ERR ARG";
    }
    if (!valid_amount(args[1], &amount)) {
        return "ERR ARG";
    }
    if (!valid_date(args[2])) {
        return "ERR ARG";
    }
    if (!valid_tag(args[3])) {
        return "ERR ARG";
    }
    doc = store_get(store, args[0]);
    if (doc == NULL) {
        return "ERR NOTFOUND";
    }
    if (!parse_int(args[2], &due)) {
        return "ERR ARG";
    }
    history_record(history, store, "UPDATE", args[0]);
    doc->amount = amount;
    doc->due = due;
    strcpy(doc->tag, args[3]);
    return NULL;
}

const char *delete_document(Store *store, History *history, char **args, int nargs) {
    int index = 0;
    if (nargs != 1) {
        return "ERR SYNTAX";
    }
    if (!valid_id(args[0])) {
        return "ERR ARG";
    }
    index = store_find(store, args[0]);
    if (index < 0) {
        return "ERR NOTFOUND";
    }
    history_record(history, store, "DELETE", args[0]);
    store_remove_at(store, index);
    return NULL;
}
