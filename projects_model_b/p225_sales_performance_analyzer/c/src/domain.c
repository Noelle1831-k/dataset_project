#include "common.h"

const char *const kRegions[4] = {"NORTH", "SOUTH", "EAST", "WEST"};
const char *const kStatuses[3] = {"OPEN", "CLOSED", "REFUNDED"};

const char *status_code_text(StatusCode code) {
    switch (code) {
        case ST_BAD_ARG:
            return "ERR BAD_ARG";
        case ST_NOT_FOUND:
            return "ERR NOT_FOUND";
        case ST_EMPTY:
            return "ERR EMPTY";
        case ST_DUP_ID:
            return "ERR DUP_ID";
        case ST_LIMIT:
            return "ERR LIMIT";
        case ST_BAD_STATE:
            return "ERR BAD_STATE";
        case ST_SYNTAX:
            return "ERR SYNTAX";
        default:
            return "OK";
    }
}

const char *dom_status_name(int status) {
    if (status == DEAL_CLOSED) {
        return "CLOSED";
    }
    if (status == DEAL_REFUNDED) {
        return "REFUNDED";
    }
    return "OPEN";
}

StatusCode dom_build(const Fields *fields, Deal *out) {
    const char *id = lex_value(fields, "id");
    const char *rep = lex_value(fields, "rep");
    const char *region = lex_value(fields, "region");
    const char *amount = lex_value(fields, "amount");
    const char *units = lex_value(fields, "units");
    int64_t value = 0;
    StatusCode status = ST_OK;
    if (id == NULL || rep == NULL || region == NULL || amount == NULL || units == NULL) {
        return ST_BAD_ARG;
    }
    status = lex_name(id, out->id);
    if (status != ST_OK) {
        return status;
    }
    status = lex_name(rep, out->rep);
    if (status != ST_OK) {
        return status;
    }
    status = lex_choice(region, kRegions, 4, out->region);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(amount, 0, 9999999, &value);
    if (status != ST_OK) {
        return status;
    }
    out->amount = value;
    value = 0;
    status = lex_int(units, 1, 9999, &value);
    if (status != ST_OK) {
        return status;
    }
    out->units = (int)value;
    out->status = DEAL_OPEN;
    return ST_OK;
}

void dom_clone(const Deal *source, Deal *target) {
    memcpy(target, source, sizeof(Deal));
}

StatusCode dom_assert_status(const Deal *deal, int expected) {
    if (deal->status != expected) {
        return ST_BAD_STATE;
    }
    return ST_OK;
}

int dom_region_index(const char *region) {
    int index = 0;
    for (index = 0; index < 4; index += 1) {
        if (strcmp(kRegions[index], region) == 0) {
            return index;
        }
    }
    return -1;
}
