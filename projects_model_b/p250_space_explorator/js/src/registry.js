"use strict";

const lexer = require("./lexer");

function createRegistry() {
  const bodies = new Map();
  const counts = {};
  for (let i = 0; i < lexer.KINDS.length; i += 1) {
    counts[lexer.KINDS[i]] = 0;
  }

  function count() {
    return bodies.size;
  }

  function has(bodyId) {
    return bodies.has(bodyId);
  }

  function get(bodyId) {
    return bodies.get(bodyId);
  }

  function add(body) {
    if (bodies.has(body.bodyId)) {
      return false;
    }
    bodies.set(body.bodyId, body);
    counts[body.kind] += 1;
    return true;
  }

  function replace(body) {
    const old = bodies.get(body.bodyId);
    if (old !== undefined) {
      counts[old.kind] -= 1;
    }
    counts[body.kind] += 1;
    bodies.set(body.bodyId, body);
  }

  function remove(bodyId) {
    const body = bodies.get(bodyId);
    if (body === undefined) {
      return null;
    }
    bodies.delete(bodyId);
    counts[body.kind] -= 1;
    return body;
  }

  function values() {
    return Array.from(bodies.values());
  }

  function kindCount(kind) {
    return counts[kind] || 0;
  }

  function allKindCounts() {
    return lexer.KINDS.map((kind) => [kind, counts[kind] || 0]);
  }

  return { count, has, get, add, replace, remove, values, kindCount, allKindCounts };
}

module.exports = { createRegistry };
