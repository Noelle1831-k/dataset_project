#include "app.hpp"

using namespace std;

MutationStatus insert_node(Store &store, History &history, int nid, const string &name,
                           const string &kind, int loc) {
  if (store.has_node(nid)) {
    return M_DUP;
  }
  Node node;
  node.id = nid;
  node.name = name;
  node.kind = kind;
  node.loc = loc;
  if (!store.add_node(node)) {
    return M_FULL;
  }
  history_record_add(history, nid);
  return M_OK;
}

MutationStatus link_nodes(Store &store, History &history, int src, int dst) {
  if (src == dst) {
    return M_SELF;
  }
  if (!store.has_node(src) || !store.has_node(dst)) {
    return M_NOTFOUND;
  }
  if (store.has_edge(src, dst)) {
    return M_DUP;
  }
  if (!store.add_edge(src, dst)) {
    return M_FULL;
  }
  history_record_dep(history, src, dst);
  return M_OK;
}

MutationStatus unlink_nodes(Store &store, History &history, int src, int dst) {
  if (src == dst) {
    return M_SELF;
  }
  if (!store.has_node(src) || !store.has_node(dst)) {
    return M_NOTFOUND;
  }
  if (!store.drop_edge(src, dst)) {
    return M_NOEDGE;
  }
  history_record_undep(history, src, dst);
  return M_OK;
}

MutationStatus delete_node(Store &store, History &history, int nid, int &removed_edges) {
  Node *node = store.get(nid);
  if (node == NULL) {
    removed_edges = 0;
    return M_NOTFOUND;
  }
  Node saved = *node;
  vector<Edge> incident;
  for (size_t index = 0; index < store.edges.size(); index += 1) {
    if (store.edges[index].src == nid || store.edges[index].dst == nid) {
      incident.push_back(store.edges[index]);
    }
  }
  removed_edges = store.drop_incident(nid);
  store.drop_node(nid);
  history_record_del(history, saved, incident);
  return M_OK;
}
