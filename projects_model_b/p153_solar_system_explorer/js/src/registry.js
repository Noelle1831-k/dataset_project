"use strict";

function createRegistry() {
  const index = new Map();
  let nextSeq = 1;

  function find(ident) {
    return index.get(ident);
  }

  function add(entity) {
    entity.seq = nextSeq;
    nextSeq += 1;
    index.set(entity.ident, entity);
  }

  function replace(entity) {
    if (!index.has(entity.ident)) {
      return false;
    }
    index.set(entity.ident, entity);
    return true;
  }

  function remove(ident) {
    const entity = index.get(ident);
    if (entity === undefined) {
      return undefined;
    }
    index.delete(ident);
    return entity;
  }

  function contains(ident) {
    return index.has(ident);
  }

  function count() {
    return index.size;
  }

  function entities() {
    return Array.from(index.values()).sort((a, b) => {
      if (a.seq !== b.seq) {
        return a.seq - b.seq;
      }
      return a.ident < b.ident ? -1 : (a.ident > b.ident ? 1 : 0);
    });
  }

  function childCount(ident) {
    let total = 0;
    for (const item of index.values()) {
      if (item.parent === ident) {
        total += 1;
      }
    }
    return total;
  }

  function isDescendant(candidate, ancestor) {
    let cursor = candidate;
    let seen = 0;
    while (cursor !== "-" && cursor !== undefined) {
      if (cursor === ancestor) {
        return true;
      }
      const node = index.get(cursor);
      if (node === undefined) {
        return false;
      }
      cursor = node.parent;
      seen += 1;
      if (seen > index.size + 1) {
        return true;
      }
    }
    return false;
  }

  return { find, add, replace, remove, contains, count, entities, childCount, isDescendant };
}

module.exports = { createRegistry };
