#include "app.h"

Store *store_init(void)
{
    Store *s = (Store *)malloc(sizeof(Store));
    if (s == NULL) {
        return NULL;
    }
    s->count = 0;
    return s;
}

Project *store_get(Store *s, const char *pid)
{
    for (int i = 0; i < s->count; i++) {
        if (strcmp(s->projects[i].pid, pid) == 0) {
            return &s->projects[i];
        }
    }
    return NULL;
}

Project *store_new(Store *s, const char *pid, const char *src,
                   const char *dst, int duration, const char **err)
{
    if (s->count >= MAX_PROJECTS) {
        *err = "CAPACITY";
        return NULL;
    }
    if (store_get(s, pid) != NULL) {
        *err = "EXISTS";
        return NULL;
    }
    Project *p = &s->projects[s->count];
    memset(p, 0, sizeof(Project));
    snprintf(p->pid, sizeof(p->pid), "%s", pid);
    snprintf(p->src, sizeof(p->src), "%s", src);
    snprintf(p->dst, sizeof(p->dst), "%s", dst);
    p->duration = duration;
    p->next_idx = 1;
    p->cue_count = 0;
    p->hist_count = 0;
    s->count++;
    return p;
}

Cue *project_find(Project *p, int idx)
{
    for (int i = 0; i < p->cue_count; i++) {
        if (p->cues[i].idx == idx) {
            return &p->cues[i];
        }
    }
    return NULL;
}

Cue *project_add_cue(Project *p, int start, int end, const char *text)
{
    if (p->cue_count >= MAX_CUES) {
        return NULL;
    }
    Cue *c = &p->cues[p->cue_count];
    memset(c, 0, sizeof(Cue));
    c->idx = p->next_idx;
    c->start = start;
    c->end = end;
    snprintf(c->text, sizeof(c->text), "%s", text);
    c->tr_count = 0;
    p->next_idx++;
    p->cue_count++;
    return c;
}

int project_remove_cue(Project *p, int idx)
{
    for (int i = 0; i < p->cue_count; i++) {
        if (p->cues[i].idx != idx) {
            continue;
        }
        for (int j = i; j + 1 < p->cue_count; j++) {
            p->cues[j] = p->cues[j + 1];
        }
        p->cue_count--;
        return 1;
    }
    return 0;
}

Translation *cue_translation(Cue *c, const char *lang)
{
    for (int i = 0; i < c->tr_count; i++) {
        if (strcmp(c->tr[i].lang, lang) == 0) {
            return &c->tr[i];
        }
    }
    return NULL;
}

void cue_set_translation(Cue *c, const char *lang, const char *text)
{
    Translation *tr = cue_translation(c, lang);
    if (tr == NULL) {
        if (c->tr_count >= MAX_TRANS) {
            return;
        }
        tr = &c->tr[c->tr_count];
        c->tr_count++;
        snprintf(tr->lang, sizeof(tr->lang), "%s", lang);
    }
    snprintf(tr->text, sizeof(tr->text), "%s", text);
}
