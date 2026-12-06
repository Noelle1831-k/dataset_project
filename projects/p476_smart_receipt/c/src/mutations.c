#include "app.h"

static int field_from_name(const char *name) {
    if (strcmp(name, "amount") == 0) {
        return FIELD_AMOUNT;
    }
    if (strcmp(name, "date") == 0) {
        return FIELD_DATE;
    }
    if (strcmp(name, "merchant") == 0) {
        return FIELD_MERCHANT;
    }
    if (strcmp(name, "category") == 0) {
        return FIELD_CATEGORY;
    }
    return FIELD_NONE;
}

void apply_add(Store *store, History *history, char **args, int argc) {
    char rid[MAX_ID_LEN + 1];
    char merchant[MAX_NAME_LEN + 1];
    char category[MAX_CAT_LEN + 1];
    long long date = 0;
    long long amount = 0;
    if (argc != 5) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_id(args[0], rid)) {
        printf("ERR ID\n");
        return;
    }
    if (!parse_date(args[1], &date)) {
        printf("ERR DATE\n");
        return;
    }
    if (!parse_name(args[2], MAX_NAME_LEN, merchant)) {
        printf("ERR NAME\n");
        return;
    }
    if (!parse_amount(args[3], false, &amount)) {
        printf("ERR AMOUNT\n");
        return;
    }
    if (!parse_category(args[4], false, category)) {
        printf("ERR NAME\n");
        return;
    }
    if (store_find(store, rid) >= 0) {
        printf("ERR DUP\n");
        return;
    }
    if (store_full(store)) {
        printf("ERR CAPACITY\n");
        return;
    }
    Receipt receipt;
    strcpy(receipt.rid, rid);
    receipt.date = date;
    strcpy(receipt.merchant, merchant);
    receipt.amount = amount;
    strcpy(receipt.category, category);
    if (!store_insert(store, &receipt)) {
        printf("ERR CAPACITY\n");
        return;
    }
    history_record_add(history, store_get(store, rid));
    printf("OK ADD %s\n", rid);
}

void apply_upd(Store *store, History *history, char **args, int argc) {
    char rid[MAX_ID_LEN + 1];
    if (argc != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_id(args[0], rid)) {
        printf("ERR ID\n");
        return;
    }
    Receipt *receipt = store_get(store, rid);
    if (receipt == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    int field = field_from_name(args[1]);
    if (field == FIELD_NONE) {
        printf("ERR FIELD\n");
        return;
    }
    long long number = 0;
    char text[MAX_NAME_LEN + 1];
    if (field == FIELD_AMOUNT) {
        if (!parse_amount(args[2], false, &number)) {
            printf("ERR AMOUNT\n");
            return;
        }
    } else if (field == FIELD_DATE) {
        if (!parse_date(args[2], &number)) {
            printf("ERR DATE\n");
            return;
        }
    } else if (field == FIELD_MERCHANT) {
        if (!parse_name(args[2], MAX_NAME_LEN, text)) {
            printf("ERR NAME\n");
            return;
        }
    } else if (field == FIELD_CATEGORY) {
        if (!parse_category(args[2], false, text)) {
            printf("ERR NAME\n");
            return;
        }
    }
    history_record_upd(history, receipt, field);
    if (field == FIELD_AMOUNT) {
        receipt->amount = number;
    } else if (field == FIELD_DATE) {
        receipt->date = number;
    } else if (field == FIELD_MERCHANT) {
        strcpy(receipt->merchant, text);
    } else {
        strcpy(receipt->category, text);
    }
    printf("OK UPD %s\n", rid);
}

void apply_del(Store *store, History *history, char **args, int argc) {
    char rid[MAX_ID_LEN + 1];
    if (argc != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_id(args[0], rid)) {
        printf("ERR ID\n");
        return;
    }
    Receipt *receipt = store_get(store, rid);
    if (receipt == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    history_record_del(history, receipt);
    store_remove(store, rid);
    printf("OK DEL %s\n", rid);
}
