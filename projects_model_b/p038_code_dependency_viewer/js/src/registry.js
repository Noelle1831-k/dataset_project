"use strict";

const { fail } = require("./lexer");
const { cloneNodes, edgeTotal } = require("./domain");

function createRegistry() {
  let nodes = {};
  let reverse = {};

  function rebuildIndex() {
    reverse = {};
    for (const ident of Object.keys(nodes)) {
      reverse[ident] = [];
    }
    for (const [ident, node] of Object.entries(nodes)) {
      for (const dep of node.deps) {
        reverse[dep].push(ident);
      }
    }
    for (const values of Object.values(reverse)) {
      values.sort((left, right) => (left < right ? -1 : left > right ? 1 : 0));
    }
  }

  function exists(ident) {
    return Object.prototype.hasOwnProperty.call(nodes, ident);
  }

  function get(ident) {
    if (!exists(ident)) {
      fail("NOT_FOUND", ident);
    }
    return nodes[ident];
  }

  function add(node) {
    if (exists(node.ident)) {
      fail("DUPLICATE", node.ident);
    }
    nodes[node.ident] = node;
    rebuildIndex();
  }

  function replace(node) {
    if (!exists(node.ident)) {
      fail("NOT_FOUND", node.ident);
    }
    nodes[node.ident] = node;
    rebuildIndex();
  }

  function remove(ident) {
    get(ident);
    delete nodes[ident];
    rebuildIndex();
  }

  function directDependents(ident) {
    return (reverse[ident] || []).slice();
  }

  function allNodes() {
    return Object.keys(nodes).sort().map((ident) => nodes[ident]);
  }

  function count() {
    return Object.keys(nodes).length;
  }

  function edges() {
    return edgeTotal(Object.values(nodes));
  }

  function snapshot() {
    return cloneNodes(nodes);
  }

  function restore(value) {
    nodes = cloneNodes(value);
    rebuildIndex();
  }

  rebuildIndex();
  return { exists, get, add, replace, remove, directDependents, allNodes, count, edges, snapshot, restore };
}

module.exports = { createRegistry };
