#include "app.h"

static int rank_score(const Guest *guest) {
    return guest->party * 100 + (4 - guest->tier) * 20;
}

static int compare_rank(const void *left, const void *right) {
    Guest *a = ((Guest **)left)[0];
    Guest *b = ((Guest **)right)[0];
    if (a->party != b->party) {
        return a->party > b->party ? -1 : 1;
    }
    if (a->tier != b->tier) {
        return a->tier < b->tier ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

void handle_rank(State *state, char **parts, int count) {
    if (count != 3) {
        printf("ERR ARITY\n");
        return;
    }
    long long limit = 0;
    if (!parse_int(parts[2], 1, 50, &limit)) {
        printf("ERR BAD_COUNT\n");
        return;
    }
    const char *eid = parts[1];
    Event *event = find_event(state, eid);
    if (event == NULL) {
        printf("ERR NO_EVENT\n");
        return;
    }
    Guest *chosen[MAX_GUESTS];
    int total = 0;
    for (int i = 0; i < event->guest_count; i += 1) {
        if (event->guests[i].status == STATUS_YES) {
            chosen[total] = &event->guests[i];
            total += 1;
        }
    }
    qsort(chosen, (size_t)total, sizeof(Guest *), compare_rank);
    int taken = total;
    if (limit < taken) {
        taken = (int)limit;
    }
    printf("RANK %s %d %d\n", eid, total, taken);
    int position = 0;
    while (position < taken) {
        Guest *guest = chosen[position];
        position += 1;
        printf("%d %s %d %d %d\n", position, guest->id, guest->party, guest->tier,
               rank_score(guest));
    }
}
