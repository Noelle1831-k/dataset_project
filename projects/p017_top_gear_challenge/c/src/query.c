#include "app.h"

static const char *status_label(const Car *car) {
    if (car->finished) {
        return "FIN";
    }
    return "RUN";
}

void query_status(State *state, const TokenList *cmd) {
    if (cmd->count != 2) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (!parse_id(cmd->item[1])) {
        printf("ERR BAD_ID\n");
        return;
    }
    Car *car = store_find(state, cmd->item[1]);
    if (car == NULL) {
        printf("ERR NO_CAR\n");
        return;
    }
    printf("STATUS %s %d %d %d %d %d %d %s\n", car->cid, car->speed, car->eff,
           car->pos, car->fuel, car->elapsed, car->points, status_label(car));
}
