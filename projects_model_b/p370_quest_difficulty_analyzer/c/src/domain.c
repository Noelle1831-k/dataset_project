#include "common.h"

bool dom_valid_id(const char *id)
{
    if (id == NULL) {
        return false;
    }
    size_t length = strlen(id);
    if (length == 0 || length >= MAX_ID || id[0] < 'a' || id[0] > 'z') {
        return false;
    }
    for (size_t i = 0; i < length; ++i) {
        char ch = id[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

StatusCode dom_require_int(const char *name, const char *raw, int *out)
{
    int64_t value = 0;
    if (!lex_parse_int(raw, &value)) {
        return ST_BAD_ARG;
    }
    int low = 0;
    int high = 0;
    if (strcmp(name, "tier") == 0) {
        low = 1;
        high = 5;
    } else if (strcmp(name, "enemy") == 0) {
        low = 0;
        high = 1000;
    } else if (strcmp(name, "skills") == 0) {
        low = 0;
        high = 20;
    } else if (strcmp(name, "time") == 0) {
        low = 0;
        high = 600;
    } else {
        return ST_BAD_ARG;
    }
    if (value < low || value > high) {
        return ST_RANGE;
    }
    *out = (int)value;
    return ST_OK;
}

static StatusCode assign_stat(Quest *quest, const char *name, int value)
{
    if (strcmp(name, "tier") == 0) {
        quest->tier = value;
    } else if (strcmp(name, "enemy") == 0) {
        quest->enemy = value;
    } else if (strcmp(name, "skills") == 0) {
        quest->skills = value;
    } else if (strcmp(name, "time") == 0) {
        quest->time = value;
    } else {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode dom_build(const Command *command, Quest *out)
{
    const Field *id_field = cmd_field(command, "id");
    if (id_field == NULL || !dom_valid_id(id_field->value)) {
        return ST_BAD_ARG;
    }
    memset(out, 0, sizeof(*out));
    strncpy(out->id, id_field->value, MAX_ID - 1);
    out->id[MAX_ID - 1] = '\0';
    const char *names[] = {"tier", "enemy", "skills", "time"};
    for (int i = 0; i < 4; ++i) {
        const Field *field = cmd_field(command, names[i]);
        if (field == NULL) {
            return ST_BAD_ARG;
        }
        int value = 0;
        StatusCode status = dom_require_int(names[i], field->value, &value);
        if (status != ST_OK) {
            return status;
        }
        assign_stat(out, names[i], value);
    }
    return ST_OK;
}

StatusCode dom_changed(const Quest *base, const Command *command, Quest *out)
{
    *out = *base;
    const char *names[] = {"tier", "enemy", "skills", "time"};
    for (int i = 0; i < 4; ++i) {
        const Field *field = cmd_field(command, names[i]);
        if (field == NULL) {
            continue;
        }
        int value = 0;
        StatusCode status = dom_require_int(names[i], field->value, &value);
        if (status != ST_OK) {
            return status;
        }
        assign_stat(out, names[i], value);
    }
    return ST_OK;
}

int dom_score(const Quest *quest)
{
    int raw = 1000 + (quest->tier - 1) * 600 + quest->enemy * 4;
    raw += quest->skills * 260 + quest->time * 5;
    return raw > 10000 ? 10000 : raw;
}

const char *dom_band(const Quest *quest)
{
    int score = dom_score(quest);
    if (score < 3500) {
        return "easy";
    }
    if (score < 5500) {
        return "moderate";
    }
    if (score < 7500) {
        return "hard";
    }
    return "brutal";
}

const char *dom_alert(const Quest *quest)
{
    return dom_score(quest) >= 8000 ? "yes" : "no";
}

void dom_line(const Quest *quest, char *buffer, size_t capacity)
{
    snprintf(buffer, capacity,
             "QUEST id=%s tier=%d enemy=%d skills=%d time=%d score=%d band=%s alert=%s",
             quest->id, quest->tier, quest->enemy, quest->skills, quest->time,
             dom_score(quest), dom_band(quest), dom_alert(quest));
}

bool dom_same(const Quest *left, const Quest *right)
{
    return strcmp(left->id, right->id) == 0 && left->tier == right->tier &&
           left->enemy == right->enemy && left->skills == right->skills &&
           left->time == right->time;
}
