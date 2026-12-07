#include "common.h"

bool dom_is_text(const char *value) {
    size_t index;
    size_t length;
    if (value == NULL) {
        return false;
    }
    length = strlen(value);
    if (length == 0 || length > 32) {
        return false;
    }
    for (index = 0; index < length; index++) {
        char ch = value[index];
        bool plain = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')
                     || (ch >= '0' && ch <= '9');
        if (!plain && ch != '_' && ch != '.' && ch != ':' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool dom_is_lang(const char *value) {
    static const char *languages[] = {"c", "cpp", "js", "py", "go", "rs", "sh"};
    size_t index;
    for (index = 0; index < sizeof(languages) / sizeof(languages[0]); index++) {
        if (strcmp(value, languages[index]) == 0) {
            return true;
        }
    }
    return false;
}

bool dom_is_status(const char *value) {
    return strcmp(value, "draft") == 0 || strcmp(value, "active") == 0
        || strcmp(value, "archived") == 0;
}

bool dom_can_transition(const char *old_status, const char *new_status) {
    if (strcmp(old_status, new_status) == 0) {
        return true;
    }
    if (strcmp(old_status, "draft") == 0) {
        return strcmp(new_status, "active") == 0
            || strcmp(new_status, "archived") == 0;
    }
    if (strcmp(old_status, "active") == 0) {
        return strcmp(new_status, "archived") == 0;
    }
    if (strcmp(old_status, "archived") == 0) {
        return strcmp(new_status, "draft") == 0;
    }
    return false;
}

void dom_fill_note(Note *note, int64_t id, const char *title, const char *lang,
                   const char *topic, int score, const char *status,
                   const char *tag) {
    memset(note, 0, sizeof(*note));
    note->id = id;
    snprintf(note->title, NOTE_TEXT, "%s", title);
    snprintf(note->lang, NOTE_TEXT, "%s", lang);
    snprintf(note->topic, NOTE_TEXT, "%s", topic);
    note->score = score;
    snprintf(note->status, NOTE_TEXT, "%s", status);
    snprintf(note->tag, NOTE_TEXT, "%s", tag);
    note->rev = 1;
}

void dom_note_line(const Note *note, char *output, size_t capacity) {
    snprintf(output, capacity,
             "NOTE id=%" PRId64 " title=%s lang=%s topic=%s score=%d "
             "status=%s tag=%s rev=%d",
             note->id, note->title, note->lang, note->topic, note->score,
             note->status, note->tag, note->rev);
}
