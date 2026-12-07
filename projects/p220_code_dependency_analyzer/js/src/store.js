"use strict";

const MAX_NODES = 2048;
const MAX_EDGES = 8192;

class Node {
  constructor(id, name, kind, loc) {
    this.id = id;
    this.name = name;
    this.kind = kind;
    this.loc = loc;
  }
}

class Store {
  constructor() {
    this.nodes = [];
    this.edges = [];
  }

  nodeCount() {
    return this.nodes.length;
  }

  edgeCount() {
    return this.edges.length;
  }

  find(nid) {
    for (let index = 0; index < this.nodes.length; index += 1) {
      if (this.nodes[index].id === nid) {
        return index;
      }
    }
    return -1;
  }

  hasNode(nid) {
    return this.find(nid) >= 0;
  }

  get(nid) {
    const index = this.find(nid);
    if (index < 0) {
      return null;
    }
    return this.nodes[index];
  }

  addNode(node) {
    if (this.nodes.length >= MAX_NODES) {
      return false;
    }
    if (this.hasNode(node.id)) {
      return false;
    }
    this.nodes.push(node);
    return true;
  }

  restoreNode(node) {
    if (this.hasNode(node.id) || this.nodes.length >= MAX_NODES) {
      return false;
    }
    this.nodes.push(node);
    return true;
  }

  dropNode(nid) {
    const index = this.find(nid);
    if (index < 0) {
      return null;
    }
    const removed = this.nodes[index];
    this.nodes.splice(index, 1);
    return removed;
  }

  hasEdge(src, dst) {
    for (const edge of this.edges) {
      if (edge[0] === src && edge[1] === dst) {
        return true;
      }
    }
    return false;
  }

  addEdge(src, dst) {
    if (this.hasEdge(src, dst) || this.edges.length >= MAX_EDGES) {
      return false;
    }
    this.edges.push([src, dst]);
    return true;
  }

  dropEdge(src, dst) {
    for (let index = 0; index < this.edges.length; index += 1) {
      const edge = this.edges[index];
      if (edge[0] === src && edge[1] === dst) {
        this.edges.splice(index, 1);
        return true;
      }
    }
    return false;
  }

  dropIncident(nid) {
    const kept = [];
    let removed = 0;
    for (const edge of this.edges) {
      if (edge[0] === nid || edge[1] === nid) {
        removed += 1;
      } else {
        kept.push(edge);
      }
    }
    this.edges = kept;
    return removed;
  }

  outgoing(nid) {
    const result = [];
    for (const edge of this.edges) {
      if (edge[0] === nid) {
        result.push(edge[1]);
      }
    }
    result.sort((left, right) => left - right);
    return result;
  }

  incoming(nid) {
    const result = [];
    for (const edge of this.edges) {
      if (edge[1] === nid) {
        result.push(edge[0]);
      }
    }
    result.sort((left, right) => left - right);
    return result;
  }

  allIds() {
    const result = [];
    for (const node of this.nodes) {
      result.push(node.id);
    }
    result.sort((left, right) => left - right);
    return result;
  }
}

module.exports = { Node, Store, MAX_NODES, MAX_EDGES };
