"use strict";

const { LexError } = require("./lexer");
const { cloneElement } = require("./domain");

function createRegistry() {
  const registry = {
    items: new Map(),
    order: [],
    edges: [],
    rev: 0,

    add(element) {
      if (registry.items.has(element.eid)) {
        throw new LexError("DUP_ID");
      }
      registry.items.set(element.eid, element);
      registry.order.push(element.eid);
      return element;
    },

    has(eid) {
      return registry.items.has(eid);
    },

    get(eid) {
      const element = registry.items.get(eid);
      if (element === undefined) {
        throw new LexError("NOT_FOUND");
      }
      return element;
    },

    ids() {
      return registry.order.slice();
    },

    elements() {
      return registry.order.map((eid) => registry.items.get(eid));
    },

    count() {
      return registry.order.length;
    },

    edgeCount() {
      return registry.edges.length;
    },

    link(source, target, label) {
      registry.get(source);
      registry.get(target);
      if (source === target) {
        throw new LexError("BAD_ARG");
      }
      for (const edge of registry.edges) {
        if (edge.from === source && edge.to === target && edge.label === label) {
          throw new LexError("DUP_EDGE");
        }
      }
      registry.edges.push({ from: source, to: target, label });
      return registry.edges.length;
    },

    outgoing(eid) {
      const rows = [];
      for (const edge of registry.edges) {
        if (edge.from === eid) {
          rows.push({ to: edge.to, label: edge.label });
        }
      }
      return rows;
    },

    snapshot() {
      return {
        rev: registry.rev,
        order: registry.order.slice(),
        items: registry.elements().map(cloneElement),
        edges: registry.edges.map((edge) => ({ ...edge })),
      };
    },

    restore(snap) {
      registry.rev = snap.rev;
      registry.order = snap.order.slice();
      registry.items = new Map();
      for (const element of snap.items) {
        const copy = cloneElement(element);
        registry.items.set(copy.eid, copy);
      }
      registry.edges = snap.edges.map((edge) => ({ ...edge }));
    },

    totals() {
      let covered = 0;
      for (const element of registry.elements()) {
        covered += element.w * element.h;
      }
      return { elements: registry.count(), edges: registry.edgeCount(), area: covered };
    },
  };
  return registry;
}

module.exports = { createRegistry };
