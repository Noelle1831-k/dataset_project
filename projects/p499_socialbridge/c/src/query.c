#include "app.h"

static int compare_profiles(const void *left, const void *right) {
    const Profile *a = *(const Profile *const *)left;
    const Profile *b = *(const Profile *const *)right;
    int id_order = 0;
    if (a->score < b->score) {
        return 1;
    }
    if (a->score > b->score) {
        return -1;
    }
    id_order = strcmp(a->id, b->id);
    return id_order;
}

static int compare_messages(const void *left, const void *right) {
    const Message *a = *(const Message *const *)left;
    const Message *b = *(const Message *const *)right;
    if (a->seq < b->seq) {
        return -1;
    }
    if (a->seq > b->seq) {
        return 1;
    }
    return 0;
}

void run_search(State *state, char **args, int nargs) {
    Profile *rows[MAX_PROFILES];
    int count = 0;
    int i = 0;
    int minimum = 0;
    if (nargs != 3) {
        printf("ERR ARGS\n");
        return;
    }
    if (strcmp(args[0], "*") != 0 && !is_role(args[0])) {
        printf("ERR ROLE\n");
        return;
    }
    if (strcmp(args[1], "*") != 0 && !is_field(args[1])) {
        printf("ERR FIELD\n");
        return;
    }
    if (!in_range(args[2], 0, 100, &minimum)) {
        printf("ERR SCORE\n");
        return;
    }
    while (i < state->profile_count) {
        Profile *profile = &state->profiles[i];
        bool role_ok = strcmp(args[0], "*") == 0 ||
                       strcmp(profile->role, args[0]) == 0;
        bool field_ok = strcmp(args[1], "*") == 0 ||
                        strcmp(profile->field, args[1]) == 0;
        if (role_ok && field_ok && profile->score >= minimum) {
            rows[count] = profile;
            count += 1;
        }
        i += 1;
    }
    qsort(rows, (size_t)count, sizeof(Profile *), compare_profiles);
    printf("RESULTS %d\n", count);
    i = 0;
    while (i < count) {
        int accepted = accepted_for(state, rows[i]->id);
        printf("%s %s %s %d %d %d\n", rows[i]->id, rows[i]->role,
               rows[i]->field, rows[i]->score, rows[i]->cap, accepted);
        i += 1;
    }
}

void run_inbox(State *state, char **args, int nargs) {
    Message *rows[MAX_MESSAGES];
    int count = 0;
    int i = 0;
    if (nargs != 1) {
        printf("ERR ARGS\n");
        return;
    }
    if (!is_ident(args[0])) {
        printf("ERR ID\n");
        return;
    }
    if (find_profile(state, args[0]) == NULL) {
        printf("ERR NOUSER\n");
        return;
    }
    while (i < state->message_count) {
        if (strcmp(state->messages[i].receiver, args[0]) == 0) {
            rows[count] = &state->messages[i];
            count += 1;
        }
        i += 1;
    }
    qsort(rows, (size_t)count, sizeof(Message *), compare_messages);
    printf("INBOX %d\n", count);
    i = 0;
    while (i < count) {
        printf("m%d %s %s\n", rows[i]->seq, rows[i]->sender, rows[i]->text);
        i += 1;
    }
}
