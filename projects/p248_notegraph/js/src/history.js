"use strict";

class History {
  constructor() {
    this.stack = [];
  }

  depth() {
    return this.stack.length;
  }

  record(op) {
    this.stack.push(op);
  }

  clear() {
    this.stack = [];
  }

  undo(graph) {
    if (this.stack.length === 0) {
      return "ERR NOTHING_TO_UNDO";
    }
    const op = this.stack.pop();
    const kind = op.kind;
    if (kind === "add_node") {
      const nodeId = op.id;
      const keys = graph.incidentEdges(nodeId);
      for (let i = 0; i < keys.length; i += 1) {
        const edge = graph.edges[keys[i]];
        graph.removeEdge(edge.src, edge.dst);
      }
      if (graph.hasNode(nodeId)) {
        delete graph.nodes[nodeId];
        delete graph.out[nodeId];
        delete graph.indeg[nodeId];
      }
      return "UNDO NODE " + nodeId;
    }
    if (kind === "add_edge") {
      graph.removeEdge(op.src, op.dst);
      return "UNDO EDGE " + op.src + " " + op.dst;
    }
    if (kind === "del_edge") {
      graph.addEdge(op.src, op.dst, op.label, op.weight);
      return "UNDO DELEDGE " + op.src + " " + op.dst;
    }
    if (kind === "del_node") {
      const node = op.node;
      graph.addNode(node.id, node.title, node.color, node.weight);
      let restored = 0;
      for (let i = 0; i < op.edges.length; i += 1) {
        const edge = op.edges[i];
        graph.addEdge(edge.src, edge.dst, edge.label, edge.weight);
        restored += 1;
      }
      return "UNDO DELNODE " + op.id + " " + restored;
    }
    return "ERR UNKNOWN_CMD";
  }
}

module.exports = { History };
