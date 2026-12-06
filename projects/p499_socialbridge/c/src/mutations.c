#include "app.h"

void cmd_add_profile(State *state, History *history, char **args, int nargs) {
    int score = 0;
    int cap = 0;
    if (nargs != 5) {
        printf("ERR ARGS\n");
        return;
    }
    if (!is_ident(args[0])) {
        printf("ERR ID\n");
        return;
    }
    if (!is_role(args[1])) {
        printf("ERR ROLE\n");
        return;
    }
    if (!is_field(args[2])) {
        printf("ERR FIELD\n");
        return;
    }
    if (!in_range(args[3], 0, 100, &score)) {
        printf("ERR SCORE\n");
        return;
    }
    if (!in_range(args[4], 0, 10, &cap)) {
        printf("ERR CAP\n");
        return;
    }
    if (strcmp(args[1], "pro") != 0 && cap != 0) {
        printf("ERR CAP\n");
        return;
    }
    if (find_profile(state, args[0]) != NULL) {
        printf("ERR EXISTS\n");
        return;
    }
    if (!add_profile(state, args[0], args[1], args[2], score, cap)) {
        printf("ERR CAP\n");
        return;
    }
    record_add_profile(history, args[0]);
    printf("OK PROFILE %s\n", args[0]);
}

void cmd_update_profile(State *state, History *history, char **args, int nargs) {
    int score = 0;
    int cap = 0;
    Profile *profile = NULL;
    int accepted = 0;
    if (nargs != 4) {
        printf("ERR ARGS\n");
        return;
    }
    if (!is_ident(args[0])) {
        printf("ERR ID\n");
        return;
    }
    if (!is_field(args[1])) {
        printf("ERR FIELD\n");
        return;
    }
    if (!in_range(args[2], 0, 100, &score)) {
        printf("ERR SCORE\n");
        return;
    }
    if (!in_range(args[3], 0, 10, &cap)) {
        printf("ERR CAP\n");
        return;
    }
    profile = find_profile(state, args[0]);
    if (profile == NULL) {
        printf("ERR NOUSER\n");
        return;
    }
    if (strcmp(profile->role, "pro") != 0 && cap != 0) {
        printf("ERR CAP\n");
        return;
    }
    accepted = accepted_for_pro(state, args[0]);
    if (strcmp(profile->role, "pro") == 0 && cap < accepted) {
        printf("ERR CAPACITY\n");
        return;
    }
    record_update_profile(history, args[0], profile->field, profile->score,
                          profile->cap);
    set_text(profile->field, FIELD_LEN, args[1]);
    profile->score = score;
    profile->cap = cap;
    printf("OK PROFILE %s\n", args[0]);
}

void cmd_delete_profile(State *state, History *history, char **args, int nargs) {
    Profile *profile = NULL;
    if (nargs != 1) {
        printf("ERR ARGS\n");
        return;
    }
    if (!is_ident(args[0])) {
        printf("ERR ID\n");
        return;
    }
    profile = find_profile(state, args[0]);
    if (profile == NULL) {
        printf("ERR NOUSER\n");
        return;
    }
    if (has_reference(state, args[0])) {
        printf("ERR BUSY\n");
        return;
    }
    record_delete_profile(history, profile);
    remove_profile(state, args[0]);
    printf("OK PROFILE %s\n", args[0]);
}

void cmd_new_request(State *state, History *history, char **args, int nargs) {
    Profile *student = NULL;
    Profile *pro = NULL;
    char rid[ID_LEN];
    if (nargs != 2) {
        printf("ERR ARGS\n");
        return;
    }
    if (!is_ident(args[0]) || !is_ident(args[1])) {
        printf("ERR ID\n");
        return;
    }
    student = find_profile(state, args[0]);
    pro = find_profile(state, args[1]);
    if (student == NULL || pro == NULL) {
        printf("ERR NOUSER\n");
        return;
    }
    if (strcmp(student->role, "student") != 0 &&
        strcmp(student->role, "grad") != 0) {
        printf("ERR ROLE\n");
        return;
    }
    if (strcmp(pro->role, "pro") != 0) {
        printf("ERR ROLE\n");
        return;
    }
    if (strcmp(args[0], args[1]) == 0) {
        printf("ERR SELF\n");
        return;
    }
    if (find_pair_request(state, args[0], args[1]) != NULL) {
        printf("ERR DUPREQ\n");
        return;
    }
    if (!add_request(state, args[0], args[1], rid)) {
        printf("ERR CAP\n");
        return;
    }
    record_new_request(history, rid);
    printf("OK REQUEST %s\n", rid);
}

void cmd_respond_request(State *state, History *history, char **args, int nargs) {
    Request *req = NULL;
    Profile *profile = NULL;
    int accepted = 0;
    if (nargs != 2) {
        printf("ERR ARGS\n");
        return;
    }
    if (!is_ident(args[0])) {
        printf("ERR ID\n");
        return;
    }
    if (strcmp(args[1], "accept") != 0 && strcmp(args[1], "decline") != 0) {
        printf("ERR ARGS\n");
        return;
    }
    req = find_request(state, args[0]);
    if (req == NULL) {
        printf("ERR NOREQ\n");
        return;
    }
    if (strcmp(req->status, "pending") != 0) {
        printf("ERR REQSTATE\n");
        return;
    }
    if (strcmp(args[1], "accept") == 0) {
        profile = find_profile(state, req->pro);
        accepted = accepted_for_pro(state, req->pro);
        if (profile == NULL || accepted >= profile->cap) {
            printf("ERR CAPACITY\n");
            return;
        }
        set_text(req->status, STATUS_LEN, "accepted");
        record_response(history, args[0]);
        printf("OK REQUEST %s ACCEPTED\n", args[0]);
        return;
    }
    set_text(req->status, STATUS_LEN, "declined");
    record_response(history, args[0]);
    printf("OK REQUEST %s DECLINED\n", args[0]);
}

void cmd_send_message(State *state, History *history, char **args, int nargs) {
    char text[TEXT_LEN];
    int seq = 0;
    if (nargs < 2) {
        printf("ERR ARGS\n");
        return;
    }
    if (!is_ident(args[0]) || !is_ident(args[1])) {
        printf("ERR ID\n");
        return;
    }
    if (find_profile(state, args[0]) == NULL) {
        printf("ERR NOUSER\n");
        return;
    }
    if (find_profile(state, args[1]) == NULL) {
        printf("ERR NOUSER\n");
        return;
    }
    if (strcmp(args[0], args[1]) == 0) {
        printf("ERR SELF\n");
        return;
    }
    if (!accepted_pair(state, args[0], args[1])) {
        printf("ERR NOTCONNECTED\n");
        return;
    }
    if (!normalize_text(args + 2, nargs - 2, text)) {
        printf("ERR TEXT\n");
        return;
    }
    seq = add_message(state, args[0], args[1], text);
    if (seq == 0) {
        printf("ERR CAP\n");
        return;
    }
    record_message(history, seq);
    printf("OK MSG m%d\n", seq);
}
