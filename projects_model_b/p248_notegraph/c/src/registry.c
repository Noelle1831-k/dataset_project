#include "common.h"

void reg_init(Registry *registry) {
  registry->node_count = 0;
  registry->edge_count = 0;
}

int reg_find_node(const Registry *registry, const char *id) {
  for (int index = 0; index < registry->node_count; index++) {
    if (strcmp(registry->nodes[index].id, id) == 0) {
      return index;
    }
  }
  return -1;
}

int reg_find_edge(const Registry *registry, const char *src, const char *dst) {
  for (int index = 0; index < registry->edge_count; index++) {
    if (strcmp(registry->edges[index].src, src) == 0 &&
        strcmp(registry->edges[index].dst, dst) == 0) {
      return index;
    }
  }
  return -1;
}

StatusCode reg_add_node(Registry *registry, const Node *node) {
  if (reg_find_node(registry, node->id) >= 0) {
    return ST_EXISTS;
  }
  if (registry->node_count >= NG_MAX_NODES) {
    return ST_BAD_ARG;
  }
  registry->nodes[registry->node_count] = *node;
  registry->node_count++;
  return ST_OK;
}

StatusCode reg_add_edge(Registry *registry, const Edge *edge) {
  if (reg_find_edge(registry, edge->src, edge->dst) >= 0) {
    return ST_EXISTS;
  }
  if (reg_find_node(registry, edge->src) < 0 ||
      reg_find_node(registry, edge->dst) < 0) {
    return ST_NOT_FOUND;
  }
  if (registry->edge_count >= NG_MAX_EDGES) {
    return ST_BAD_ARG;
  }
  registry->edges[registry->edge_count] = *edge;
  registry->edge_count++;
  return ST_OK;
}

StatusCode reg_remove_node(Registry *registry, const char *id) {
  int found = reg_find_node(registry, id);
  if (found < 0) {
    return ST_NOT_FOUND;
  }
  for (int index = found; index + 1 < registry->node_count; index++) {
    registry->nodes[index] = registry->nodes[index + 1];
  }
  registry->node_count--;
  int write = 0;
  for (int index = 0; index < registry->edge_count; index++) {
    Edge edge = registry->edges[index];
    if (strcmp(edge.src, id) == 0 || strcmp(edge.dst, id) == 0) {
      continue;
    }
    registry->edges[write] = edge;
    write++;
  }
  registry->edge_count = write;
  return ST_OK;
}

StatusCode reg_remove_edge(Registry *registry, const char *src, const char *dst) {
  int found = reg_find_edge(registry, src, dst);
  if (found < 0) {
    return ST_NOT_FOUND;
  }
  for (int index = found; index + 1 < registry->edge_count; index++) {
    registry->edges[index] = registry->edges[index + 1];
  }
  registry->edge_count--;
  return ST_OK;
}

Incident reg_incident(const Registry *registry, const char *id) {
  Incident result = {0, 0, 0, 0};
  for (int index = 0; index < registry->edge_count; index++) {
    const Edge *edge = &registry->edges[index];
    if (strcmp(edge->dst, id) == 0) {
      result.incoming++;
      result.in_weight += edge->weight;
    }
    if (strcmp(edge->src, id) == 0) {
      result.outgoing++;
      result.out_weight += edge->weight;
    }
  }
  return result;
}

int64_t reg_influence(const Registry *registry, const Node *node) {
  Incident counts = reg_incident(registry, node->id);
  return (int64_t)node->weight * 2 + counts.in_weight + counts.out_weight;
}
