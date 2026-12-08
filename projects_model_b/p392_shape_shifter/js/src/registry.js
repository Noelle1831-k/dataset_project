"use strict";

const { DomainError } = require("./domain");

function createRegistry() {
  let items = Object.create(null);

  return {
    clear() {
      items = Object.create(null);
    },
    size() {
      return Object.keys(items).length;
    },
    contains(ident) {
      return Object.prototype.hasOwnProperty.call(items, ident);
    },
    get(ident) {
      if (!this.contains(ident)) throw new DomainError("ID");
      return items[ident];
    },
    add(piece) {
      if (this.contains(piece.id)) throw new DomainError("DUP");
      items[piece.id] = piece;
    },
    replace(piece) {
      if (!this.contains(piece.id)) throw new DomainError("NOT_FOUND");
      items[piece.id] = piece;
    },
    remove(ident) {
      if (!this.contains(ident)) throw new DomainError("NOT_FOUND");
      const piece = items[ident];
      delete items[ident];
      return piece;
    },
    ownerAt(x, y, ignore = null) {
      const ids = Object.keys(items);
      for (const ident of ids) {
        const piece = items[ident];
        if (piece.id !== ignore && piece.x === x && piece.y === y) return piece;
      }
      return null;
    },
    ordered() {
      return Object.keys(items).sort((left, right) => {
        if (left < right) return -1;
        if (left > right) return 1;
        return 0;
      }).map((ident) => items[ident]);
    },
    clone() {
      const copy = createRegistry();
      for (const ident of Object.keys(items)) copy.add(items[ident].clone());
      return copy;
    },
  };
}

module.exports = { createRegistry };
