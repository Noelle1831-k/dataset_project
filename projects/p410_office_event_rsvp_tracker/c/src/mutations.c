#include "app.h"

void handle_event(State *state, char **parts, int count) {
    if (count != 5) {
        printf("ERR ARITY\n");
        return;
    }
    const char *eid = parts[1];
    if (!is_name_token(eid, 16)) {
        printf("ERR BAD_ID\n");
        return;
    }
    const char *name = parts[2];
    if (!is_name_token(name, 24)) {
        printf("ERR BAD_NAME\n");
        return;
    }
    long long capacity = 0;
    if (!parse_int(parts[3], 1, 500, &capacity)) {
        printf("ERR BAD_CAPACITY\n");
        return;
    }
    long long start = 0;
    if (!parse_int(parts[4], 0, 1000000, &start)) {
        printf("ERR BAD_TIME\n");
        return;
    }
    if (find_event(state, eid) != NULL) {
        printf("ERR DUP_EVENT\n");
        return;
    }
    if (state->event_count >= MAX_EVENTS) {
        printf("ERR FULL\n");
        return;
    }
    Event event;
    copy_text(event.id, sizeof(event.id), eid);
    copy_text(event.name, sizeof(event.name), name);
    event.capacity = (int)capacity;
    event.start = (int)start;
    event.guest_count = 0;
    add_event(state, &event);
    Action action;
    action.kind = ACT_EVENT;
    copy_text(action.eid, sizeof(action.eid), eid);
    action.guest[0] = '\0';
    action.prev_status = STATUS_PENDING;
    action.prev_party = 0;
    action.prev_ts = -1;
    push_action(state, &action);
    printf("OK EVENT %s %d %d\n", event.id, event.capacity, event.start);
}

void handle_invite(State *state, char **parts, int count) {
    if (count != 4) {
        printf("ERR ARITY\n");
        return;
    }
    const char *eid = parts[1];
    const char *gid = parts[2];
    if (!is_name_token(gid, 12)) {
        printf("ERR BAD_ID\n");
        return;
    }
    long long tier = 0;
    if (!parse_int(parts[3], 1, 3, &tier)) {
        printf("ERR BAD_TIER\n");
        return;
    }
    Event *event = find_event(state, eid);
    if (event == NULL) {
        printf("ERR NO_EVENT\n");
        return;
    }
    if (find_guest(event, gid) != NULL) {
        printf("ERR DUP_GUEST\n");
        return;
    }
    if (event->guest_count >= MAX_GUESTS) {
        printf("ERR FULL\n");
        return;
    }
    Guest guest;
    copy_text(guest.id, sizeof(guest.id), gid);
    guest.tier = (int)tier;
    guest.status = STATUS_PENDING;
    guest.party = 0;
    guest.ts = -1;
    add_guest(event, &guest);
    Action action;
    action.kind = ACT_INVITE;
    copy_text(action.eid, sizeof(action.eid), eid);
    copy_text(action.guest, sizeof(action.guest), gid);
    action.prev_status = STATUS_PENDING;
    action.prev_party = 0;
    action.prev_ts = -1;
    push_action(state, &action);
    printf("OK INVITE %s %s %d\n", eid, gid, guest.tier);
}

void handle_rsvp(State *state, char **parts, int count) {
    if (count != 6) {
        printf("ERR ARITY\n");
        return;
    }
    int status = parse_status(parts[3], false);
    if (status < 0) {
        printf("ERR BAD_STATUS\n");
        return;
    }
    long long party = 0;
    if (!parse_int(parts[4], 1, 20, &party)) {
        printf("ERR BAD_PARTY\n");
        return;
    }
    long long ts = 0;
    if (!parse_int(parts[5], 0, 1000000, &ts)) {
        printf("ERR BAD_TIME\n");
        return;
    }
    const char *eid = parts[1];
    const char *gid = parts[2];
    Event *event = find_event(state, eid);
    if (event == NULL) {
        printf("ERR NO_EVENT\n");
        return;
    }
    Guest *guest = find_guest(event, gid);
    if (guest == NULL) {
        printf("ERR NO_GUEST\n");
        return;
    }
    Action action;
    action.kind = ACT_RSVP;
    copy_text(action.eid, sizeof(action.eid), eid);
    copy_text(action.guest, sizeof(action.guest), gid);
    action.prev_status = guest->status;
    action.prev_party = guest->party;
    action.prev_ts = guest->ts;
    push_action(state, &action);
    int stored = 0;
    if (status != STATUS_NO) {
        stored = (int)party;
    }
    guest->status = status;
    guest->party = stored;
    guest->ts = (int)ts;
    printf("OK RSVP %s %s %s %d\n", eid, gid, status_name(status), stored);
}
