#include "app.h"
#include <ctype.h>

static void copy_text(char *dest, size_t size, const char *source) {
    snprintf(dest, size, "%s", source);
}

int mutation_add(Store *store, History *history, char **args, int argc,
                 char *out, size_t out_size) {
    if (argc != 5) {
        copy_text(out, out_size, "ERR ARG");
        return 1;
    }
    if (!valid_id(args[0])) {
        copy_text(out, out_size, "ERR ID");
        return 1;
    }
    if (!valid_word(args[1])) {
        copy_text(out, out_size, "ERR NAME");
        return 1;
    }
    int age = 0;
    if (!parse_int(args[2], &age) || age < 18 || age > 99) {
        copy_text(out, out_size, "ERR AGE");
        return 1;
    }
    char city[WORD_LEN + 1];
    if (!normalize_city(args[3], city)) {
        copy_text(out, out_size, "ERR CITY");
        return 1;
    }
    char tags[MAX_INTERESTS][TAG_LEN + 1];
    int tag_count = 0;
    if (!parse_interests(args[4], tags, &tag_count)) {
        copy_text(out, out_size, "ERR INTERESTS");
        return 1;
    }
    if (store_exists(store, args[0])) {
        copy_text(out, out_size, "ERR EXISTS");
        return 1;
    }
    if (store_count(store) >= MAX_PROFILES) {
        copy_text(out, out_size, "ERR CAPACITY");
        return 1;
    }
    char action[64];
    snprintf(action, sizeof(action), "ADD %s", args[0]);
    history_record(history, action, store);
    Profile profile;
    memset(&profile, 0, sizeof(profile));
    copy_text(profile.id, sizeof(profile.id), args[0]);
    copy_text(profile.name, sizeof(profile.name), args[1]);
    profile.age = age;
    copy_text(profile.city, sizeof(profile.city), city);
    for (int i = 0; i < tag_count; i += 1) {
        copy_text(profile.interests[i], TAG_LEN + 1, tags[i]);
    }
    profile.interest_count = tag_count;
    store_put(store, &profile);
    snprintf(out, out_size, "OK ADD %s", args[0]);
    return 0;
}

int mutation_update(Store *store, History *history, char **args, int argc,
                    char *out, size_t out_size) {
    if (argc != 3) {
        copy_text(out, out_size, "ERR ARG");
        return 1;
    }
    if (!valid_id(args[0])) {
        copy_text(out, out_size, "ERR ID");
        return 1;
    }
    char field[32];
    size_t length = strlen(args[1]);
    if (length >= sizeof(field)) {
        copy_text(out, out_size, "ERR FIELD");
        return 1;
    }
    for (size_t i = 0; i < length; i += 1) {
        field[i] = (char)tolower((unsigned char)args[1][i]);
    }
    field[length] = '\0';
    if (strcmp(field, "name") != 0 && strcmp(field, "age") != 0 &&
        strcmp(field, "city") != 0 && strcmp(field, "interests") != 0) {
        copy_text(out, out_size, "ERR FIELD");
        return 1;
    }
    Profile *profile = store_find(store, args[0]);
    if (profile == NULL) {
        copy_text(out, out_size, "ERR NO_USER");
        return 1;
    }
    char word[WORD_LEN + 1];
    word[0] = '\0';
    int age = 0;
    char tags[MAX_INTERESTS][TAG_LEN + 1];
    int tag_count = 0;
    if (strcmp(field, "name") == 0) {
        if (!valid_word(args[2])) {
            copy_text(out, out_size, "ERR NAME");
            return 1;
        }
        copy_text(word, sizeof(word), args[2]);
    } else if (strcmp(field, "city") == 0) {
        if (!normalize_city(args[2], word)) {
            copy_text(out, out_size, "ERR CITY");
            return 1;
        }
    } else if (strcmp(field, "age") == 0) {
        if (!parse_int(args[2], &age) || age < 18 || age > 99) {
            copy_text(out, out_size, "ERR AGE");
            return 1;
        }
    } else {
        if (!parse_interests(args[2], tags, &tag_count)) {
            copy_text(out, out_size, "ERR INTERESTS");
            return 1;
        }
    }
    char action[64];
    snprintf(action, sizeof(action), "UPDATE %s %s", args[0], field);
    history_record(history, action, store);
    if (strcmp(field, "name") == 0) {
        copy_text(profile->name, sizeof(profile->name), word);
    } else if (strcmp(field, "city") == 0) {
        copy_text(profile->city, sizeof(profile->city), word);
    } else if (strcmp(field, "age") == 0) {
        profile->age = age;
    } else {
        for (int i = 0; i < tag_count; i += 1) {
            copy_text(profile->interests[i], TAG_LEN + 1, tags[i]);
        }
        profile->interest_count = tag_count;
    }
    snprintf(out, out_size, "OK UPDATE %s", args[0]);
    return 0;
}

int mutation_delete(Store *store, History *history, char **args, int argc,
                    char *out, size_t out_size) {
    if (argc != 1) {
        copy_text(out, out_size, "ERR ARG");
        return 1;
    }
    if (!valid_id(args[0])) {
        copy_text(out, out_size, "ERR ID");
        return 1;
    }
    if (!store_exists(store, args[0])) {
        copy_text(out, out_size, "ERR NO_USER");
        return 1;
    }
    char action[64];
    snprintf(action, sizeof(action), "DELETE %s", args[0]);
    history_record(history, action, store);
    store_remove(store, args[0]);
    snprintf(out, out_size, "OK DELETE %s", args[0]);
    return 0;
}
