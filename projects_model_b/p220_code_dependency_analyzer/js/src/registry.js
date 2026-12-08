// Indexed module repository with aggregate counters.
"use strict";

const {
  createNode,
  linkAdj,
  unlinkAdj,
  MAX_MODULES,
  MAX_EDGES,
} = require("./domain");

function edgeKey(src, dst) {
  return src + "\u0000" + dst;
}

function compareEdges(left, right) {
  if (left[0] < right[0]) {
    return -1;
  }
  if (left[0] > right[0]) {
    return 1;
  }
  if (left[1] < right[1]) {
    return -1;
  }
  if (left[1] > right[1]) {
    return 1;
  }
  return 0;
}

function createRegistry() {
  const nodes = new Map();
  const edgeList = [];
  const edgeKeys = new Set();

  function nodeCount() {
    return nodes.size;
  }

  function edgeCount() {
    return edgeList.length;
  }

  function has(name) {
    return nodes.has(name);
  }

  function get(name) {
    return nodes.get(name);
  }

  function isEmpty() {
    return nodes.size === 0;
  }

  function addNode(name, loc) {
    if (nodes.has(name) || nodes.size >= MAX_MODULES) {
      return undefined;
    }
    const node = createNode(name, loc);
    nodes.set(name, node);
    return node;
  }

  function dropNode(name) {
    const node = nodes.get(name);
    if (node === undefined) {
      return -1;
    }
    const lost = node.outEdges.size + node.inEdges.size;
    node.outEdges.forEach((dst) => {
      const other = nodes.get(dst);
      if (other !== undefined) {
        unlinkAdj(node, other);
      }
      edgeKeys.delete(edgeKey(name, dst));
      const at = edgeList.findIndex((e) => e[0] === name && e[1] === dst);
      if (at >= 0) {
        edgeList.splice(at, 1);
      }
    });
    node.inEdges.forEach((src) => {
      const other = nodes.get(src);
      if (other !== undefined) {
        unlinkAdj(other, node);
      }
      edgeKeys.delete(edgeKey(src, name));
      const at = edgeList.findIndex((e) => e[0] === src && e[1] === name);
      if (at >= 0) {
        edgeList.splice(at, 1);
      }
    });
    nodes.delete(name);
    return lost;
  }

  function addEdge(src, dst) {
    const s = nodes.get(src);
    const d = nodes.get(dst);
    if (s === undefined || d === undefined) {
      return false;
    }
    if (src === dst || edgeKeys.has(edgeKey(src, dst))) {
      return false;
    }
    if (edgeList.length >= MAX_EDGES) {
      return false;
    }
    linkAdj(s, d);
    edgeKeys.add(edgeKey(src, dst));
    edgeList.push([src, dst]);
    return true;
  }

  function dropEdge(src, dst) {
    const key = edgeKey(src, dst);
    if (!edgeKeys.has(key)) {
      return false;
    }
    const s = nodes.get(src);
    const d = nodes.get(dst);
    if (s !== undefined && d !== undefined) {
      unlinkAdj(s, d);
    }
    edgeKeys.delete(key);
    const at = edgeList.findIndex((e) => e[0] === src && e[1] === dst);
    if (at >= 0) {
      edgeList.splice(at, 1);
    }
    return true;
  }

  function hasEdge(src, dst) {
    return edgeKeys.has(edgeKey(src, dst));
  }

  function successors(name) {
    const node = nodes.get(name);
    return node === undefined ? [] : Array.from(node.outEdges).sort();
  }

  function predecessors(name) {
    const node = nodes.get(name);
    return node === undefined ? [] : Array.from(node.inEdges).sort();
  }

  function roots() {
    const out = [];
    nodes.forEach((node, name) => {
      if (node.inEdges.size === 0) {
        out.push(name);
      }
    });
    return out.sort();
  }

  function leaves() {
    const out = [];
    nodes.forEach((node, name) => {
      if (node.outEdges.size === 0) {
        out.push(name);
      }
    });
    return out.sort();
  }

  function sortedNames() {
    return Array.from(nodes.keys()).sort();
  }

  function sortedEdges() {
    return edgeList.slice().sort(compareEdges);
  }

  function reset() {
    nodes.clear();
    edgeList.length = 0;
    edgeKeys.clear();
  }

  return {
    nodes,
    edgeList,
    edgeKeys,
    nodeCount,
    edgeCount,
    has,
    get,
    isEmpty,
    addNode,
    dropNode,
    addEdge,
    dropEdge,
    hasEdge,
    successors,
    predecessors,
    roots,
    leaves,
    sortedNames,
    sortedEdges,
    reset,
  };
}

module.exports = { createRegistry, compareEdges, edgeKey };
