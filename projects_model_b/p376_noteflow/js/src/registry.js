/* Indexed note repository and active-link aggregation. */
"use strict";

const { FlowError, copyNote } = require("./domain");

const SEP = "\u0000";

function createRegistry() {
  const notes = new Map();
  const links = new Set();

  function edgeKey(source, target) {
    return source + SEP + target;
  }

  const registry = {
    getAny(ident) {
      return notes.get(ident) || null;
    },
    getActive(ident) {
      const note = notes.get(ident);
      return note && note.active ? note : null;
    },
    add(note) {
      if (notes.has(note.ident)) throw new FlowError("EXISTS");
      notes.set(note.ident, note);
    },
    insertCopy(note) {
      notes.set(note.ident, copyNote(note));
    },
    activeNotes() {
      const rows = [];
      for (const note of notes.values()) {
        if (note.active) rows.push(note);
      }
      return rows;
    },
    activeCount() {
      let total = 0;
      for (const note of notes.values()) {
        if (note.active) total += 1;
      }
      return total;
    },
    addLink(source, target) {
      const key = edgeKey(source, target);
      if (links.has(key)) throw new FlowError("LINK_EXISTS");
      links.add(key);
    },
    restoreLink(source, target) {
      links.add(edgeKey(source, target));
    },
    hasLink(source, target) {
      return links.has(edgeKey(source, target));
    },
    degrees(ident) {
      let outgoing = 0;
      let incoming = 0;
      for (const edge of links) {
        const split = edge.split(SEP);
        const source = split[0];
        const target = split[1];
        if (source === ident && registry.getActive(target)) outgoing += 1;
        if (target === ident && registry.getActive(source)) incoming += 1;
      }
      return [outgoing, incoming];
    },
    linked(ident) {
      const [outgoing, incoming] = registry.degrees(ident);
      return outgoing + incoming > 0;
    },
    snapshot() {
      const clone = createRegistry();
      for (const note of notes.values()) clone.insertCopy(note);
      for (const edge of links) {
        const split = edge.split(SEP);
        clone.restoreLink(split[0], split[1]);
      }
      return clone;
    },
  };
  return registry;
}

module.exports = { createRegistry };
