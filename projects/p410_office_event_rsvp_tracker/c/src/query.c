#include "app.h"

static int compare_guest_id(const void *left, const void *right) {
    Guest *a = ((Guest **)left)[0];
    Guest *b = ((Guest **)right)[0];
    return strcmp(a->id, b->id);
}

void handle_list(State *state, char **parts, int count) {
    if (count != 2 && count != 3) {
        printf("ERR ARITY\n");
        return;
    }
    const char *eid = parts[1];
    Event *event = find_event(state, eid);
    if (event == NULL) {
        printf("ERR NO_EVENT\n");
        return;
    }
    int wanted = -1;
    if (count == 3) {
        wanted = parse_status(parts[2], true);
        if (wanted < 0) {
            printf("ERR BAD_STATUS\n");
            return;
        }
    }
    Guest *ordered[MAX_GUESTS];
    int total = event->guest_count;
    for (int i = 0; i < total; i += 1) {
        ordered[i] = &event->guests[i];
    }
    qsort(ordered, (size_t)total, sizeof(Guest *), compare_guest_id);
    int visible = 0;
    for (int i = 0; i < total; i += 1) {
        if (wanted >= 0 && ordered[i]->status != wanted) {
            continue;
        }
        visible += 1;
    }
    printf("LIST %s %d\n", eid, visible);
    for (int i = 0; i < total; i += 1) {
        Guest *guest = ordered[i];
        if (wanted >= 0 && guest->status != wanted) {
            continue;
        }
        printf("%s %d %s %d %d\n", guest->id, guest->tier, status_name(guest->status),
               guest->party, guest->ts);
    }
}
