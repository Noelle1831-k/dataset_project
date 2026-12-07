const MAX_ROADS = 2000;

function byId(left, right) {
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

class Store {
  constructor() {
    this.roads = new Map();
  }

  get(roadId) {
    return this.roads.get(roadId);
  }

  put(road) {
    this.roads.set(road.id, road);
  }

  remove(roadId) {
    const road = this.roads.get(roadId);
    this.roads.delete(roadId);
    return road;
  }

  all() {
    return Array.from(this.roads.values());
  }

  count() {
    return this.roads.size;
  }

  nodeIds() {
    const nodes = new Set();
    for (const road of this.roads.values()) {
      nodes.add(road.a);
      nodes.add(road.b);
    }
    return Array.from(nodes).sort((left, right) => left - right);
  }

  sortedRoads() {
    return this.all().sort(byId);
  }

  adjacency() {
    const graph = new Map();
    for (const road of this.sortedRoads()) {
      if (!graph.has(road.a)) {
        graph.set(road.a, []);
      }
      if (!graph.has(road.b)) {
        graph.set(road.b, []);
      }
      graph.get(road.a).push({ node: road.b, road });
      graph.get(road.b).push({ node: road.a, road });
    }
    return graph;
  }
}

module.exports = { Store, MAX_ROADS };
