"use strict";

const { fail } = require("./lexer");

const KIND_MODULE = "module";
const KIND_CLASS = "class";
const KINDS = [KIND_MODULE, KIND_CLASS];
const MIN_COMPLEXITY = 0;
const MAX_COMPLEXITY = 1000;

function parseKind(token) {
  if (!KINDS.includes(token)) {
    fail("KIND", token);
  }
  return token;
}

function createNode(ident, kind, complexity, deps) {
  return { ident, kind, complexity, deps: deps.slice() };
}

function buildNode(ident, kind, complexity, deps) {
  if (deps.includes(ident)) {
    fail("SELF_DEP", ident);
  }
  if (new Set(deps).size !== deps.length) {
    fail("DUP_DEP", ident);
  }
  return createNode(ident, kind, complexity, deps);
}

function edgeTotal(nodes) {
  let total = 0;
  for (const node of nodes) {
    total += node.deps.length;
  }
  return total;
}

function cloneNodes(nodes) {
  const result = {};
  for (const [ident, node] of Object.entries(nodes)) {
    result[ident] = createNode(node.ident, node.kind, node.complexity, node.deps);
  }
  return result;
}

function nodeLine(node, impact) {
  return `NODE id=${node.ident} kind=${node.kind} complexity=${node.complexity} deps=${node.deps.length} impact=${impact}`;
}

function compareText(left, right) {
  if (left < right) {
    return -1;
  }
  return left > right ? 1 : 0;
}

module.exports = {
  KIND_MODULE, KIND_CLASS, KINDS, MIN_COMPLEXITY, MAX_COMPLEXITY,
  parseKind, createNode, buildNode, edgeTotal, cloneNodes, nodeLine, compareText,
};
