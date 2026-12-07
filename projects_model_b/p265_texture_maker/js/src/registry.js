const { ProtocolError } = require("./lexer");

function createRegistry() {
  const items = new Map();
  let created = 0;

  function add(texture) {
    if (items.has(texture.ident)) return false;
    items.set(texture.ident, texture);
    created += 1;
    return true;
  }

  function has(ident) {
    return items.has(ident);
  }

  function get(ident) {
    if (!items.has(ident)) throw new ProtocolError("NOT_FOUND");
    return items.get(ident);
  }

  function all() {
    return Array.from(items.values()).sort((left, right) =>
      left.ident < right.ident ? -1 : left.ident > right.ident ? 1 : 0);
  }

  function count() {
    return items.size;
  }

  return { add, has, get, all, count, created: () => created };
}

module.exports = { createRegistry };
