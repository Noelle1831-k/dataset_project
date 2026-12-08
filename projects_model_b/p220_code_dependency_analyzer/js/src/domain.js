// Domain entities, status constants and invariant helpers.
"use strict";

const ERR_ARGS = "ARGS";
const ERR_NOENT = "NOENT";
const ERR_DUP = "DUP";
const ERR_EDGE = "EDGE";
const ERR_CYCLE = "CYCLE";
const ERR_EMPTY = "EMPTY";
const ERR_UNKNOWN = "UNKNOWN";

const MAX_MODULES = 2000;
const MAX_EDGES = 20000;
const MAX_LOC = 1000000;

function createNode(name, loc) {
  return { name, loc, outEdges: new Set(), inEdges: new Set() };
}

function fanOut(node) {
  return node.outEdges.size;
}

function fanIn(node) {
  return node.inEdges.size;
}

function sortedDeps(node) {
  return Array.from(node.outEdges).sort();
}

function degreeTotal(node) {
  return node.outEdges.size + node.inEdges.size;
}

function hasAdj(node, other) {
  return node.outEdges.has(other);
}

function linkAdj(src, dst) {
  src.outEdges.add(dst.name);
  dst.inEdges.add(src.name);
}

function unlinkAdj(src, dst) {
  src.outEdges.delete(dst.name);
  dst.inEdges.delete(src.name);
}

function makeNode(name, loc) {
  if (typeof name !== "string" || loc < 0 || loc > MAX_LOC) {
    return undefined;
  }
  return createNode(name, loc);
}

function makeEdge(src, dst) {
  if (src === dst) {
    return undefined;
  }
  return { src, dst };
}

function isValidTransition(before, after) {
  if (typeof before !== "number" || typeof after !== "number") {
    return false;
  }
  if (before < 0 || after < 0) {
    return false;
  }
  return before <= after;
}

function densityBp(nodes, edges) {
  if (nodes <= 1) {
    return 0;
  }
  const denom = nodes * (nodes - 1);
  return Math.floor((edges * 10000) / denom);
}

function formatPair(src, dst) {
  return src + ">" + dst;
}

module.exports = {
  ERR_ARGS,
  ERR_NOENT,
  ERR_DUP,
  ERR_EDGE,
  ERR_CYCLE,
  ERR_EMPTY,
  ERR_UNKNOWN,
  MAX_MODULES,
  MAX_EDGES,
  MAX_LOC,
  createNode,
  fanOut,
  fanIn,
  sortedDeps,
  degreeTotal,
  hasAdj,
  linkAdj,
  unlinkAdj,
  makeNode,
  makeEdge,
  isValidTransition,
  densityBp,
  formatPair,
};
