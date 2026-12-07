#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

int reg_notebook_index(const Registry *reg, const char *id) {
    for (int i = 0; i < reg->nb_count; i += 1) {
        if (strcmp(reg->notebooks[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

int reg_page_index(const Registry *reg, const char *id) {
    for (int i = 0; i < reg->page_count; i += 1) {
        if (strcmp(reg->pages[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

int reg_idea_index(const Registry *reg, const char *id) {
    for (int i = 0; i < reg->idea_count; i += 1) {
        if (strcmp(reg->ideas[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

const Notebook *reg_notebook(const Registry *reg, const char *id) {
    int index = reg_notebook_index(reg, id);
    return index < 0 ? NULL : &reg->notebooks[index];
}

const Page *reg_page(const Registry *reg, const char *id) {
    int index = reg_page_index(reg, id);
    return index < 0 ? NULL : &reg->pages[index];
}

const Idea *reg_idea(const Registry *reg, const char *id) {
    int index = reg_idea_index(reg, id);
    return index < 0 ? NULL : &reg->ideas[index];
}

int reg_capacity_left(const Registry *reg, const char *kind) {
    if (strcmp(kind, "notebook") == 0) {
        return NB_CAP - reg->nb_count;
    }
    if (strcmp(kind, "page") == 0) {
        return PAGE_CAP - reg->page_count;
    }
    return IDEA_CAP - reg->idea_count;
}

bool reg_add_notebook(Registry *reg, const Notebook *nb) {
    if (reg->nb_count >= NB_CAP) {
        return false;
    }
    reg->notebooks[reg->nb_count] = *nb;
    reg->nb_count += 1;
    return true;
}

bool reg_add_page(Registry *reg, const Page *page) {
    if (reg->page_count >= PAGE_CAP) {
        return false;
    }
    reg->pages[reg->page_count] = *page;
    reg->page_count += 1;
    return true;
}

bool reg_add_idea(Registry *reg, const Idea *idea) {
    if (reg->idea_count >= IDEA_CAP) {
        return false;
    }
    reg->seq += 1;
    reg->ideas[reg->idea_count] = *idea;
    reg->ideas[reg->idea_count].seq = reg->seq;
    reg->idea_count += 1;
    return true;
}

bool reg_set_idea(Registry *reg, const Idea *idea) {
    int index = reg_idea_index(reg, idea->id);
    if (index < 0) {
        return false;
    }
    reg->ideas[index] = *idea;
    return true;
}

static void sort_page_rows(Page *rows, int count) {
    for (int i = 1; i < count; i += 1) {
        Page key = rows[i];
        int j = i - 1;
        while (j >= 0 && (rows[j].order > key.order ||
               (rows[j].order == key.order && strcmp(rows[j].id, key.id) > 0))) {
            rows[j + 1] = rows[j];
            j -= 1;
        }
        rows[j + 1] = key;
    }
}

int reg_pages_of(const Registry *reg, const char *nb, Page *out, int max) {
    int count = 0;
    for (int i = 0; i < reg->page_count && count < max; i += 1) {
        if (strcmp(reg->pages[i].nb, nb) == 0) {
            out[count] = reg->pages[i];
            count += 1;
        }
    }
    sort_page_rows(out, count);
    return count;
}

static void sort_idea_rows(Idea *rows, int count) {
    for (int i = 1; i < count; i += 1) {
        Idea key = rows[i];
        int j = i - 1;
        while (j >= 0 && (rows[j].seq > key.seq ||
               (rows[j].seq == key.seq && strcmp(rows[j].id, key.id) > 0))) {
            rows[j + 1] = rows[j];
            j -= 1;
        }
        rows[j + 1] = key;
    }
}

int reg_page_ideas(const Registry *reg, const char *page, Idea *out, int max) {
    int count = 0;
    for (int i = 0; i < reg->idea_count && count < max; i += 1) {
        if (strcmp(reg->ideas[i].page, page) == 0) {
            out[count] = reg->ideas[i];
            count += 1;
        }
    }
    sort_idea_rows(out, count);
    return count;
}

int reg_ideas_of(const Registry *reg, const char *nb, Idea *out, int max) {
    int count = 0;
    for (int i = 0; i < reg->idea_count && count < max; i += 1) {
        const Page *page = reg_page(reg, reg->ideas[i].page);
        if (page != NULL && strcmp(page->nb, nb) == 0) {
            out[count] = reg->ideas[i];
            count += 1;
        }
    }
    sort_idea_rows(out, count);
    return count;
}

int reg_remove_idea(Registry *reg, const char *id) {
    int index = reg_idea_index(reg, id);
    if (index < 0) {
        return 0;
    }
    reg->ideas[index] = reg->ideas[reg->idea_count - 1];
    reg->idea_count -= 1;
    return 1;
}

int reg_remove_page(Registry *reg, const char *id) {
    int index = reg_page_index(reg, id);
    if (index < 0) {
        return 0;
    }
    int removed = 0;
    int cursor = 0;
    while (cursor < reg->idea_count) {
        if (strcmp(reg->ideas[cursor].page, id) == 0) {
            reg->ideas[cursor] = reg->ideas[reg->idea_count - 1];
            reg->idea_count -= 1;
            removed += 1;
        } else {
            cursor += 1;
        }
    }
    reg->pages[index] = reg->pages[reg->page_count - 1];
    reg->page_count -= 1;
    return removed + 1;
}

int reg_remove_notebook(Registry *reg, const char *id) {
    int index = reg_notebook_index(reg, id);
    if (index < 0) {
        return 0;
    }
    Page victims[PAGE_CAP];
    int pages = reg_pages_of(reg, id, victims, PAGE_CAP);
    int removed = 0;
    for (int i = 0; i < pages; i += 1) {
        removed += reg_remove_page(reg, victims[i].id);
    }
    reg->notebooks[index] = reg->notebooks[reg->nb_count - 1];
    reg->nb_count -= 1;
    return removed + 1;
}

void reg_clone(const Registry *source, Registry *target) {
    *target = *source;
}
