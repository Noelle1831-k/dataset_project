"use strict";

const SEP = "\u0001";

function edgeKey(src, dst) {
  return src + SEP + dst;
}

class Graph {
  constructor() {
    this.nodes = {};
    this.edges = {};
    this.out = {};
    this.indeg = {};
  }

  addNode(nodeId, title, color, weight) {
    this.nodes[nodeId] = { id: nodeId, title: title, color: color, weight: weight };
    this.out[nodeId] = [];
    this.indeg[nodeId] = 0;
  }

  addEdge(src, dst, label, weight) {
    this.edges[edgeKey(src, dst)] = { src: src, dst: dst, label: label, weight: weight };
    const bucket = this.out[src];
    bucket.push(dst);
    bucket.sort();
    this.indeg[dst] += 1;
  }

  removeEdge(src, dst) {
    const key = edgeKey(src, dst);
    if (!(key in this.edges)) {
      return false;
    }
    delete this.edges[key];
    const bucket = this.out[src];
    const at = bucket.indexOf(dst);
    if (at >= 0) {
      bucket.splice(at, 1);
    }
    this.indeg[dst] -= 1;
    return true;
  }

  incidentEdges(nodeId) {
    const found = [];
    const keys = Object.keys(this.edges).sort();
    for (let i = 0; i < keys.length; i += 1) {
      const edge = this.edges[keys[i]];
      if (edge.src === nodeId || edge.dst === nodeId) {
        found.push(edgeKey(edge.src, edge.dst));
      }
    }
    return found;
  }

  nodeIds() {
    return Object.keys(this.nodes).sort();
  }

  edgeKeys() {
    return Object.keys(this.edges).sort();
  }

  hasNode(nodeId) {
    return nodeId in this.nodes;
  }

  hasEdge(src, dst) {
    return edgeKey(src, dst) in this.edges;
  }

  degree(nodeId) {
    return this.out[nodeId].length + this.indeg[nodeId];
  }
}

module.exports = { Graph, edgeKey, SEP };
