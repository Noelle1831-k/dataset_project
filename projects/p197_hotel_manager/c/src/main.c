#include "app.h"

void dispatch(HotelState *hotel, History *history, Token *tokens, int ntok, Out *out) {
    const char *command = tokens[0];
    if (strcmp(command, "INIT") == 0) {
        do_init(hotel, history, tokens, ntok, out);
        return;
    }
    if (strcmp(command, "ADDROOM") == 0) {
        do_addroom(hotel, history, tokens, ntok, out);
        return;
    }
    if (strcmp(command, "BOOK") == 0) {
        do_book(hotel, history, tokens, ntok, out);
        return;
    }
    if (strcmp(command, "CHECKIN") == 0) {
        do_checkin(hotel, history, tokens, ntok, out);
        return;
    }
    if (strcmp(command, "CHECKOUT") == 0) {
        do_checkout(hotel, history, tokens, ntok, out);
        return;
    }
    if (strcmp(command, "PRICE") == 0) {
        do_price(hotel, history, tokens, ntok, out);
        return;
    }
    if (strcmp(command, "STAFF") == 0) {
        do_staff(hotel, history, tokens, ntok, out);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        char label[LABEL_LEN];
        if (ntok != 1) {
            out_add(out, "ERR ARG");
            return;
        }
        if (!history_undo(hotel, history, label)) {
            out_add(out, "ERR UNDO");
            return;
        }
        char buf[OUT_LINE_LEN];
        snprintf(buf, sizeof(buf), "OK undo %s", label);
        out_add(out, buf);
        return;
    }
    if (strcmp(command, "QUERY") == 0) {
        do_query(hotel, tokens, ntok, out);
        return;
    }
    if (strcmp(command, "RANK") == 0) {
        do_rank(hotel, tokens, ntok, out);
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        if (ntok != 1) {
            out_add(out, "ERR ARG");
            return;
        }
        do_stats(hotel, out);
        return;
    }
    if (strcmp(command, "STATE") == 0) {
        if (ntok != 1) {
            out_add(out, "ERR ARG");
            return;
        }
        do_state(hotel, history, out);
        return;
    }
    if (strcmp(command, "HELP") == 0) {
        out_add(out, "OK commands INIT ADDROOM BOOK CHECKIN CHECKOUT PRICE STAFF "
                    "UNDO QUERY RANK STATS STATE");
        return;
    }
    out_add(out, "ERR CMD");
}

int main(void) {
    HotelState *hotel = (HotelState *)calloc(1, sizeof(HotelState));
    History *history = (History *)calloc(1, sizeof(History));
    if (hotel == NULL || history == NULL) {
        free(hotel);
        free(history);
        return 0;
    }
    hotel_reset(hotel, 0, 0);
    history_clear(history);
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Token tokens[MAX_TOKENS];
        int ntok = tokenize(line, tokens, MAX_TOKENS);
        if (ntok == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        Out out;
        out.count = 0;
        dispatch(hotel, history, tokens, ntok, &out);
        for (int i = 0; i < out.count; ++i) {
            printf("%s\n", out.lines[i]);
        }
    }
    free(hotel);
    free(history);
    return 0;
}
