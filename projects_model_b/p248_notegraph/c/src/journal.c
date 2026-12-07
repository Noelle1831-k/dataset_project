#include "common.h"

void jrn_init(Journal *journal) {
  journal->count = 0;
}

Snapshot *jrn_capture_add_node(const Node *node) {
  Snapshot *snapshot = calloc(1, sizeof(Snapshot));
  if (snapshot == NULL) {
    return NULL;
  }
  snapshot->kind = SNAP_ADD_NODE;
  snapshot->node = *node;
  return snapshot;
}

Snapshot *jrn_capture_add_edge(const Edge *edge) {
  Snapshot *snapshot = calloc(1, sizeof(Snapshot));
  if (snapshot == NULL) {
    return NULL;
  }
  snapshot->kind = SNAP_ADD_EDGE;
  snapshot->edge = *edge;
  return snapshot;
}

Snapshot *jrn_capture_update(const Node *old_node) {
  Snapshot *snapshot = calloc(1, sizeof(Snapshot));
  if (snapshot == NULL) {
    return NULL;
  }
  snapshot->kind = SNAP_UPDATE;
  snapshot->node = *old_node;
  return snapshot;
}

Snapshot *jrn_capture_remove(const Registry *registry, const char *id) {
  int node_index = reg_find_node(registry, id);
  if (node_index < 0) {
    return NULL;
  }
  int incident_count = 0;
  for (int index = 0; index < registry->edge_count; index++) {
    const Edge *edge = &registry->edges[index];
    if (strcmp(edge->src, id) == 0 || strcmp(edge->dst, id) == 0) {
      incident_count++;
    }
  }
  size_t size = sizeof(Snapshot) + (size_t)incident_count * sizeof(Edge);
  Snapshot *snapshot = calloc(1, size);
  if (snapshot == NULL) {
    return NULL;
  }
  snapshot->kind = SNAP_REMOVE;
  snapshot->node = registry->nodes[node_index];
  snapshot->incident_count = incident_count;
  int write = 0;
  for (int index = 0; index < registry->edge_count; index++) {
    const Edge *edge = &registry->edges[index];
    if (strcmp(edge->src, id) == 0 || strcmp(edge->dst, id) == 0) {
      snapshot->incident[write++] = *edge;
    }
  }
  return snapshot;
}

void jrn_remember(Journal *journal, Snapshot *snapshot) {
  if (journal->count >= NG_MAX_SNAPSHOTS) {
    free(journal->items[0]);
    for (int index = 1; index < journal->count; index++) {
      journal->items[index - 1] = journal->items[index];
    }
    journal->count--;
  }
  journal->items[journal->count++] = snapshot;
}

int jrn_available(const Journal *journal) {
  return journal->count;
}

static StatusCode jrn_apply(Registry *registry, const Snapshot *snapshot) {
  if (snapshot->kind == SNAP_ADD_NODE) {
    return reg_remove_node(registry, snapshot->node.id);
  }
  if (snapshot->kind == SNAP_ADD_EDGE) {
    return reg_remove_edge(registry, snapshot->edge.src, snapshot->edge.dst);
  }
  if (snapshot->kind == SNAP_UPDATE) {
    int found = reg_find_node(registry, snapshot->node.id);
    if (found < 0) {
      return ST_NOT_FOUND;
    }
    registry->nodes[found] = snapshot->node;
    return ST_OK;
  }
  StatusCode status = reg_add_node(registry, &snapshot->node);
  if (status != ST_OK) {
    return status;
  }
  for (int index = 0; index < snapshot->incident_count; index++) {
    status = reg_add_edge(registry, &snapshot->incident[index]);
    if (status != ST_OK) {
      return status;
    }
  }
  return ST_OK;
}

StatusCode jrn_rollback(Registry *registry, Journal *journal, int steps) {
  if (steps < 1 || steps > journal->count) {
    return ST_BAD_ARG;
  }
  for (int step = 0; step < steps; step++) {
    Snapshot *snapshot = journal->items[--journal->count];
    StatusCode status = jrn_apply(registry, snapshot);
    free(snapshot);
    if (status != ST_OK) {
      return status;
    }
  }
  return ST_OK;
}

void jrn_free(Journal *journal) {
  for (int index = 0; index < journal->count; index++) {
    free(journal->items[index]);
  }
  journal->count = 0;
}
