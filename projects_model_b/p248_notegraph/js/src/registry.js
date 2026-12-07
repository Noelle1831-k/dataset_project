"use strict";

const { CliError } = require("./lexer");
const { cloneNode, cloneEdge, edgeKey } = require("./domain");

function createRegistry() {
  const nodes = new Map();
  const edges = new Map();

  function addNode(node) {
    if (nodes.has(node.id)) {
      throw new CliError("EXISTS");
    }
    nodes.set(node.id, node);
  }

  function addEdge(edge) {
    const key = edgeKey(edge);
    if (edges.has(key)) {
      throw new CliError("EXISTS");
    }
    if (!nodes.has(edge.src) || !nodes.has(edge.dst)) {
      throw new CliError("NOT_FOUND");
    }
    edges.set(key, edge);
  }

  function removeNode(ident) {
    if (!nodes.has(ident)) {
      throw new CliError("NOT_FOUND");
    }
    nodes.delete(ident);
    let removed = 0;
    for (const [key, edge] of edges) {
      if (edge.src === ident || edge.dst === ident) {
        edges.delete(key);
        removed += 1;
      }
    }
    return removed;
  }

  function nodeCount() {
    return nodes.size;
  }

  function edgeCount() {
    return edges.size;
  }

  function incidentWeights(ident) {
    let incoming = 0;
    let outgoing = 0;
    let inWeight = 0;
    let outWeight = 0;
    for (const edge of edges.values()) {
      if (edge.dst === ident) {
        incoming += 1;
        inWeight += edge.weight;
      }
      if (edge.src === ident) {
        outgoing += 1;
        outWeight += edge.weight;
      }
    }
    return { incoming, outgoing, inWeight, outWeight };
  }

  function influence(node) {
    const counts = incidentWeights(node.id);
    const score = node.weight * 2 + counts.inWeight + counts.outWeight;
    return { score, incoming: counts.incoming, outgoing: counts.outgoing };
  }

  function clone() {
    const copy = createRegistry();
    for (const node of nodes.values()) {
      copy.nodes.set(node.id, cloneNode(node));
    }
    for (const [key, edge] of edges) {
      copy.edges.set(key, cloneEdge(edge));
    }
    return copy;
  }

  function restore(snapshot) {
    nodes.clear();
    edges.clear();
    for (const node of snapshot.nodes.values()) {
      nodes.set(node.id, cloneNode(node));
    }
    for (const [key, edge] of snapshot.edges) {
      edges.set(key, cloneEdge(edge));
    }
  }

  return {
    nodes, edges, addNode, addEdge, removeNode, nodeCount, edgeCount,
    incidentWeights, influence, clone, restore
  };
}

module.exports = { createRegistry };
