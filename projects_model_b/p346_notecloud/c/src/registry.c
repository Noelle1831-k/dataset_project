#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(Registry));
    reg->next_nb = 1;
    reg->next_note = 1;
    reg->rev = 0;
}

void reg_touch(Registry *reg) {
    reg->rev += 1;
}

bool reg_name_taken(const Registry *reg, const char *name) {
    int i;
    for (i = 0; i < reg->nb_count; i++) {
        if (strcmp(reg->notebooks[i].name, name) == 0) {
            return true;
        }
    }
    return false;
}

Notebook *reg_find_notebook(Registry *reg, int64_t id) {
    int i;
    for (i = 0; i < reg->nb_count; i++) {
        if (reg->notebooks[i].id == id) {
            return &reg->notebooks[i];
        }
    }
    return NULL;
}

Note *reg_find_note(Registry *reg, int64_t id) {
    int i;
    for (i = 0; i < reg->note_count; i++) {
        if (reg->notes[i].id == id) {
            return &reg->notes[i];
        }
    }
    return NULL;
}

Notebook *reg_add_notebook(Registry *reg, const char *name,
                           const char *visibility) {
    Notebook *nb;
    if (reg->nb_count >= NC_MAX_NOTEBOOKS) {
        return NULL;
    }
    nb = &reg->notebooks[reg->nb_count];
    memset(nb, 0, sizeof(Notebook));
    nb->id = reg->next_nb++;
    snprintf(nb->name, sizeof(nb->name), "%s", name);
    snprintf(nb->visibility, sizeof(nb->visibility), "%s", visibility);
    reg->nb_count++;
    return nb;
}

Note *reg_add_note(Registry *reg, int64_t nb_id, const char *title,
                   const Note *template_note, int64_t words, int64_t pinned) {
    Notebook *nb = reg_find_notebook(reg, nb_id);
    Note *note;
    int i;
    if (nb == NULL || reg->note_count >= NC_MAX_NOTES ||
        nb->link_count >= NC_MAX_LINKS) {
        return NULL;
    }
    note = &reg->notes[reg->note_count];
    memset(note, 0, sizeof(Note));
    note->id = reg->next_note++;
    note->nb = nb_id;
    snprintf(note->title, sizeof(note->title), "%s", title);
    note->tag_count = template_note->tag_count;
    for (i = 0; i < template_note->tag_count; i++) {
        snprintf(note->tags[i], NC_TAG_MAX, "%s", template_note->tags[i]);
    }
    note->words = words;
    note->pinned = pinned;
    note->rev = 1;
    reg->note_count++;
    nb->links[nb->link_count++] = note->id;
    return note;
}

bool reg_delete_note(Registry *reg, int64_t id) {
    int index = -1;
    int i;
    int64_t owner;
    Notebook *nb;
    for (i = 0; i < reg->note_count; i++) {
        if (reg->notes[i].id == id) {
            index = i;
            break;
        }
    }
    if (index < 0) {
        return false;
    }
    owner = reg->notes[index].nb;
    memmove(&reg->notes[index], &reg->notes[index + 1],
            sizeof(Note) * (size_t)(reg->note_count - index - 1));
    reg->note_count--;
    nb = reg_find_notebook(reg, owner);
    if (nb != NULL) {
        for (i = 0; i < nb->link_count; i++) {
            if (nb->links[i] == id) {
                memmove(&nb->links[i], &nb->links[i + 1],
                        sizeof(int64_t) * (size_t)(nb->link_count - i - 1));
                nb->link_count--;
                break;
            }
        }
    }
    return true;
}

void reg_restore_note(Registry *reg, const Note *note) {
    Notebook *nb;
    Note *existing;
    int pos;
    int i;
    existing = reg_find_note(reg, note->id);
    if (existing != NULL) {
        memcpy(existing, note, sizeof(Note));
        nb = reg_find_notebook(reg, note->nb);
        if (nb == NULL) {
            return;
        }
        for (i = 0; i < nb->link_count; i++) {
            if (nb->links[i] == note->id) {
                return;
            }
        }
        if (nb->link_count < NC_MAX_LINKS) {
            nb->links[nb->link_count++] = note->id;
        }
        return;
    }
    if (reg->note_count >= NC_MAX_NOTES) {
        return;
    }
    pos = 0;
    while (pos < reg->note_count && reg->notes[pos].id < note->id) {
        pos++;
    }
    memmove(&reg->notes[pos + 1], &reg->notes[pos],
            sizeof(Note) * (size_t)(reg->note_count - pos));
    memcpy(&reg->notes[pos], note, sizeof(Note));
    reg->note_count++;
    nb = reg_find_notebook(reg, note->nb);
    if (nb == NULL) {
        return;
    }
    for (i = 0; i < nb->link_count; i++) {
        if (nb->links[i] == note->id) {
            return;
        }
    }
    if (nb->link_count < NC_MAX_LINKS) {
        pos = 0;
        while (pos < nb->link_count && nb->links[pos] < note->id) {
            pos++;
        }
        memmove(&nb->links[pos + 1], &nb->links[pos],
                sizeof(int64_t) * (size_t)(nb->link_count - pos));
        nb->links[pos] = note->id;
        nb->link_count++;
    }
}

void reg_drop_notebook(Registry *reg, int64_t id) {
    Notebook *nb = reg_find_notebook(reg, id);
    int index;
    int i;
    if (nb == NULL) {
        return;
    }
    index = (int)(nb - reg->notebooks);
    for (i = nb->link_count - 1; i >= 0; i--) {
        reg_delete_note(reg, nb->links[i]);
    }
    memmove(&reg->notebooks[index], &reg->notebooks[index + 1],
            sizeof(Notebook) * (size_t)(reg->nb_count - index - 1));
    reg->nb_count--;
}

int reg_notes_in(Registry *reg, int64_t nb_id, Note **rows, int max) {
    Notebook *nb = reg_find_notebook(reg, nb_id);
    int count = 0;
    int i;
    if (nb == NULL) {
        return 0;
    }
    for (i = 0; i < nb->link_count && count < max; i++) {
        Note *note = reg_find_note(reg, nb->links[i]);
        if (note != NULL) {
            rows[count++] = note;
        }
    }
    return count;
}

int reg_live_notes(Registry *reg, Note **rows, int max) {
    int count = reg->note_count < max ? reg->note_count : max;
    int i;
    for (i = 0; i < count; i++) {
        rows[i] = &reg->notes[i];
    }
    return count;
}
