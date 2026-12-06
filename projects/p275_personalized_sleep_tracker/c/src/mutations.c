#include "app.h"

static void emit_err(const char *code) {
    printf("ERR %s\n", code);
}

static int in_range(int field, int value) {
    if (field == FIELD_BED || field == FIELD_WAKE) {
        return value >= 0 && value <= 1439;
    }
    if (field == FIELD_QUALITY) {
        return value >= 1 && value <= 100;
    }
    if (field == FIELD_CAFFEINE) {
        return value >= 0 && value <= 600;
    }
    if (field == FIELD_EXERCISE) {
        return value >= 0 && value <= 240;
    }
    return 0;
}

void handle_user(World *world, char **toks, int ntok) {
    char uid[UID_LEN];
    char name[NAME_LEN];
    int target = 0;
    int chrono = 0;
    if (ntok != 5) {
        emit_err("SYNTAX");
        return;
    }
    if (!parse_uid(toks[1], uid)) {
        emit_err("ARGS");
        return;
    }
    if (!parse_name(toks[2], name)) {
        emit_err("ARGS");
        return;
    }
    if (!parse_int(toks[3], &target)) {
        emit_err("SYNTAX");
        return;
    }
    if (target < 240 || target > 600) {
        emit_err("DOMAIN");
        return;
    }
    if (!parse_chrono(toks[4], &chrono)) {
        emit_err("ARGS");
        return;
    }
    if (find_user(world, uid) != NULL) {
        emit_err("EXISTS");
        return;
    }
    if (register_user(world, uid, name, target, chrono) == NULL) {
        emit_err("FULL");
        return;
    }
    printf("OK USER %s\n", uid);
}

void handle_log(World *world, char **toks, int ntok) {
    User *user = NULL;
    int lid = 0;
    char date[DATE_LEN];
    int nums[5];
    int bed = 0;
    int wake = 0;
    int dur = 0;
    int valid = 0;
    Log log;
    Action action;
    int index = 0;
    if (ntok != 9) {
        emit_err("SYNTAX");
        return;
    }
    user = find_user(world, toks[1]);
    if (user == NULL) {
        emit_err("NOENT");
        return;
    }
    if (!parse_int(toks[2], &lid)) {
        emit_err("SYNTAX");
        return;
    }
    if (lid < 1 || lid > 99999) {
        emit_err("DOMAIN");
        return;
    }
    if (!parse_date(toks[3], date)) {
        emit_err("ARGS");
        return;
    }
    while (index < 5) {
        if (!parse_int(toks[index + 4], &nums[index])) {
            emit_err("SYNTAX");
            return;
        }
        index += 1;
    }
    bed = nums[0];
    wake = nums[1];
    dur = norm_duration(bed, wake);
    valid = bed >= 0 && bed <= 1439 && wake >= 0 && wake <= 1439;
    valid = valid && dur >= MIN_DURATION && dur <= MAX_DURATION;
    valid = valid && nums[2] >= 1 && nums[2] <= 100;
    valid = valid && nums[3] >= 0 && nums[3] <= 600;
    valid = valid && nums[4] >= 0 && nums[4] <= 240;
    if (!valid) {
        emit_err("DOMAIN");
        return;
    }
    if (find_log(user, lid) != NULL) {
        emit_err("EXISTS");
        return;
    }
    if (user->nlogs >= MAX_LOGS) {
        emit_err("FULL");
        return;
    }
    log.lid = lid;
    snprintf(log.date, DATE_LEN, "%s", date);
    log.bed = bed;
    log.wake = wake;
    log.quality = nums[2];
    log.caffeine = nums[3];
    log.exercise = nums[4];
    user->logs[user->nlogs] = log;
    user->nlogs += 1;
    action.kind = KIND_CREATE;
    action.lid = lid;
    action.field = 0;
    action.has_snap = 0;
    memset(&action.snap, 0, sizeof(Log));
    record_action(user, &action);
    printf("OK LOG %s %d\n", user->uid, lid);
}

void handle_upd(World *world, char **toks, int ntok) {
    User *user = NULL;
    int lid = 0;
    int field = 0;
    int value = 0;
    int old = 0;
    int dur = 0;
    char date[DATE_LEN];
    Log *log = NULL;
    Action action;
    if (ntok != 5) {
        emit_err("SYNTAX");
        return;
    }
    user = find_user(world, toks[1]);
    if (user == NULL) {
        emit_err("NOENT");
        return;
    }
    if (!parse_int(toks[2], &lid)) {
        emit_err("SYNTAX");
        return;
    }
    if (!parse_field(toks[3], &field)) {
        emit_err("ARGS");
        return;
    }
    log = find_log(user, lid);
    if (log == NULL) {
        emit_err("NOENT");
        return;
    }
    action.kind = KIND_UPDATE;
    action.lid = lid;
    action.field = field;
    action.has_snap = 1;
    copy_log(log, &action.snap);
    if (field == FIELD_DATE) {
        if (!parse_date(toks[4], date)) {
            emit_err("ARGS");
            return;
        }
        snprintf(log->date, DATE_LEN, "%s", date);
    } else {
        if (!parse_int(toks[4], &value)) {
            emit_err("SYNTAX");
            return;
        }
        if (!in_range(field, value)) {
            emit_err("DOMAIN");
            return;
        }
        old = read_field(log, field);
        write_field(log, field, value);
        dur = norm_duration(log->bed, log->wake);
        if ((field == FIELD_BED || field == FIELD_WAKE) &&
            (dur < MIN_DURATION || dur > MAX_DURATION)) {
            write_field(log, field, old);
            emit_err("DOMAIN");
            return;
        }
    }
    record_action(user, &action);
    printf("OK UPD %s %d\n", user->uid, lid);
}

void handle_del(World *world, char **toks, int ntok) {
    User *user = NULL;
    int lid = 0;
    int index = 0;
    int move = 0;
    Action action;
    if (ntok != 3) {
        emit_err("SYNTAX");
        return;
    }
    user = find_user(world, toks[1]);
    if (user == NULL) {
        emit_err("NOENT");
        return;
    }
    if (!parse_int(toks[2], &lid)) {
        emit_err("SYNTAX");
        return;
    }
    index = index_of(user, lid);
    if (index < 0) {
        emit_err("NOENT");
        return;
    }
    action.kind = KIND_DELETE;
    action.lid = lid;
    action.field = 0;
    action.has_snap = 1;
    copy_log(&user->logs[index], &action.snap);
    move = index;
    while (move + 1 < user->nlogs) {
        user->logs[move] = user->logs[move + 1];
        move += 1;
    }
    user->nlogs -= 1;
    record_action(user, &action);
    printf("OK DEL %s %d\n", user->uid, lid);
}
