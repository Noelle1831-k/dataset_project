#include "app.h"

int insert_node(Store *store, History *history, int nid, const char *name,
                const char *kind, int loc) {
  if (store_has_node(store, nid)) {
    return M_DUP;
  }
  Node node;
  node.id = nid;
  strncpy(node.name, name, MAX_NAME - 1);
  node.name[MAX_NAME - 1] = '\0';
  strncpy(node.kind, kind, sizeof(node.kind) - 1);
  node.kind[sizeof(node.kind) - 1] = '\0';
  node.loc = loc;
  if (!store_add_node(store, &node)) {
    return M_FULL;
  }
  history_record_add(history, nid);
  return M_OK;
}

int link_nodes(Store *store, History *history, int src, int dst) {
  if (src == dst) {
    return M_SELF;
  }
  if (!store_has_node(store, src) || !store_has_node(store, dst)) {
    return M_NOTFOUND;
  }
  if (store_has_edge(store, src, dst)) {
    return M_DUP;
  }
  if (!store_add_edge(store, src, dst)) {
    return M_FULL;
  }
  history_record_dep(history, src, dst);
  return M_OK;
}

int unlink_nodes(Store *store, History *history, int src, int dst) {
  if (src == dst) {
    return M_SELF;
  }
  if (!store_has_node(store, src) || !store_has_node(store, dst)) {
    return M_NOTFOUND;
  }
  if (!store_drop_edge(store, src, dst)) {
    return M_NOEDGE;
  }
  history_record_undep(history, src, dst);
  return M_OK;
}

int delete_node(Store *store, History *history, int nid, int *removed) {
  Node *node = store_get(store, nid);
  if (node == NULL) {
    *removed = 0;
    return M_NOTFOUND;
  }
  Node saved = *node;
  int incident_count = 0;
  for (int index = 0; index < store->edge_count; index += 1) {
    if (store->edges[index].src == nid || store->edges[index].dst == nid) {
      incident_count += 1;
    }
  }
  Edge *incident = NULL;
  if (incident_count > 0) {
    incident = (Edge *)malloc((size_t)incident_count * sizeof(Edge));
    int filled = 0;
    for (int index = 0; index < store->edge_count; index += 1) {
      if (store->edges[index].src == nid || store->edges[index].dst == nid) {
        if (incident != NULL) {
          incident[filled] = store->edges[index];
          filled += 1;
        }
      }
    }
  }
  *removed = store_drop_incident(store, nid);
  store_drop_node(store, nid);
  history_record_del(history, &saved, incident, incident_count);
  return M_OK;
}
