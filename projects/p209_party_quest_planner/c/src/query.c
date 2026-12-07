#include "app.h"

static void upper_copy(char *dest, size_t cap, const char *src) {
    size_t i = 0;
    while (src[i] != '\0' && i + 1 < cap) {
        dest[i] = (char)toupper((unsigned char)src[i]);
        i += 1;
    }
    dest[i] = '\0';
}

static void list_quests(State *st, char *tok[], int n) {
    int filtered = 0;
    const char *tag = "";
    if (n == 3) {
        if (!valid_tag(tok[2])) {
            printf("ERR ARG\n");
            return;
        }
        tag = tok[2];
        filtered = 1;
    }
    int count = 0;
    int i = 0;
    while (i < st->nq) {
        Quest *quest = &st->quests[i];
        if (!filtered || strcmp(quest->tag, tag) == 0) {
            printf("Q %d %s %s %s %d %d %d %d\n", quest->id, quest->name,
                   status_name(quest->status), quest->tag, quest->diff,
                   quest->deadline, quest->team_n, quest->work);
            count += 1;
        }
        i += 1;
    }
    if (count == 0) {
        printf("OK EMPTY\n");
    } else {
        printf("OK %d\n", count);
    }
}

static void list_members(State *st, char *tok[], int n) {
    int filtered = 0;
    int role = 0;
    if (n == 3) {
        role = role_index(tok[2]);
        if (role < 0) {
            printf("ERR ARG\n");
            return;
        }
        filtered = 1;
    }
    int count = 0;
    int i = 0;
    while (i < st->nm) {
        Member *member = &st->members[i];
        if (!filtered || strcmp(member->role, role_name(role)) == 0) {
            printf("M %d %s %s %d %d\n", member->id, member->name, member->role,
                   member->power, member->quest);
            count += 1;
        }
        i += 1;
    }
    if (count == 0) {
        printf("OK EMPTY\n");
    } else {
        printf("OK %d\n", count);
    }
}

void cmd_list(State *st, History *hist, char *tok[], int n) {
    char kind[16];
    (void)hist;
    if (n < 2 || n > 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    upper_copy(kind, sizeof(kind), tok[1]);
    if (strcmp(kind, "QUESTS") == 0) {
        list_quests(st, tok, n);
        return;
    }
    if (strcmp(kind, "MEMBERS") == 0) {
        list_members(st, tok, n);
        return;
    }
    printf("ERR SYNTAX\n");
}
