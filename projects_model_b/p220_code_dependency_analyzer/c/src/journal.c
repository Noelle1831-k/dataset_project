#include "common.h"

void jrn_init(Journal *journal)
{
    journal->frames = NULL;
    journal->n = 0;
    journal->cap = 0;
    journal->applied = 0;
}

void jrn_capture(Journal *journal, const Registry *reg, const char *label, Snapshot *snap)
{
    (void)journal;
    snap->n_nodes = reg->n_nodes;
    snap->n_edges = reg->n_edges;
    snap->names = NULL;
    snap->locs = NULL;
    snap->edges = NULL;
    snprintf(snap->label, sizeof(snap->label), "%s", label);
    if (snap->n_nodes > 0) {
        snap->names = (AdjName *)malloc((size_t)snap->n_nodes * sizeof(AdjName));
        snap->locs = (int64_t *)malloc((size_t)snap->n_nodes * sizeof(int64_t));
        if (snap->names == NULL || snap->locs == NULL) {
            free(snap->names);
            free(snap->locs);
            snap->names = NULL;
            snap->locs = NULL;
            snap->n_nodes = 0;
            snap->n_edges = 0;
            return;
        }
        for (int i = 0; i < snap->n_nodes; i += 1) {
            memcpy(snap->names[i], reg->nodes[i].name, MOD_NAME_MAX);
            snap->locs[i] = reg->nodes[i].loc;
        }
    }
    if (snap->n_edges > 0) {
        snap->edges = (Edge *)malloc((size_t)snap->n_edges * sizeof(Edge));
        if (snap->edges == NULL) {
            snap->n_edges = 0;
            return;
        }
        for (int i = 0; i < snap->n_edges; i += 1) {
            snap->edges[i] = reg->edges[i];
        }
    }
}

void jrn_push(Journal *journal, Snapshot *snap)
{
    if (journal->n >= JOURNAL_CAP) {
        free(journal->frames[0].names);
        free(journal->frames[0].locs);
        free(journal->frames[0].edges);
        for (int i = 1; i < journal->n; i += 1) {
            journal->frames[i - 1] = journal->frames[i];
        }
        journal->n -= 1;
    }
    if (journal->n >= journal->cap) {
        int grown = journal->cap == 0 ? 8 : journal->cap * 2;
        Snapshot *fresh = (Snapshot *)realloc(journal->frames,
                                              (size_t)grown * sizeof(Snapshot));
        if (fresh == NULL) {
            return;
        }
        journal->frames = fresh;
        journal->cap = grown;
    }
    journal->frames[journal->n] = *snap;
    journal->n += 1;
}

void jrn_restore(Registry *reg, const Snapshot *snap)
{
    reg_reset(reg);
    for (int i = 0; i < snap->n_nodes; i += 1) {
        reg_add_node(reg, snap->names[i], snap->locs[i]);
    }
    for (int i = 0; i < snap->n_edges; i += 1) {
        reg_add_edge(reg, snap->edges[i].src, snap->edges[i].dst);
    }
}

int64_t jrn_rollback(Journal *journal, Registry *reg, int64_t steps)
{
    int64_t done = 0;
    while (done < steps && journal->n > 0) {
        Snapshot snap = journal->frames[journal->n - 1];
        journal->n -= 1;
        jrn_restore(reg, &snap);
        free(snap.names);
        free(snap.locs);
        free(snap.edges);
        done += 1;
    }
    journal->applied += done;
    return done;
}

int jrn_depth(const Journal *journal)
{
    return journal->n;
}

void jrn_free(Journal *journal)
{
    for (int i = 0; i < journal->n; i += 1) {
        free(journal->frames[i].names);
        free(journal->frames[i].locs);
        free(journal->frames[i].edges);
    }
    free(journal->frames);
    journal->frames = NULL;
    journal->n = 0;
    journal->cap = 0;
}
