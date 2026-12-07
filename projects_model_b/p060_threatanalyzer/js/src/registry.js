"use strict";
const { fail } = require("./lexer");

function createRegistry() {
  const items = {};
  return {
    get(id) {
      return items[id];
    },
    add(threat) {
      if (Object.prototype.hasOwnProperty.call(items, threat.id)) fail("exists");
      items[threat.id] = threat;
    },
    put(threat) {
      items[threat.id] = threat;
    },
    remove(id) {
      if (!Object.prototype.hasOwnProperty.call(items, id)) fail("not_found");
      delete items[id];
    },
    all() {
      return Object.keys(items).map((id) => items[id]);
    },
    count() {
      return Object.keys(items).length;
    }
  };
}

module.exports = { createRegistry };
