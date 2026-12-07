"use strict";

const { parentLabel } = require("./domain");

function createRegistry() {
  const items = new Map();

  function lookup(fid) {
    return items.get(fid);
  }

  function add(folder) {
    items.set(folder.fid, folder);
  }

  function remove(fid) {
    items.delete(fid);
  }

  function update(fid, size, files) {
    const folder = items.get(fid);
    folder.size = size;
    folder.files = files;
  }

  function count() {
    return items.size;
  }

  function entries(parent) {
    const all = Array.from(items.values());
    if (parent === undefined || parent === null) {
      return all;
    }
    return all.filter((folder) => folder.parent === parent);
  }

  function childStats(parent) {
    const kids = entries(parent);
    const total = kids.reduce((acc, folder) => acc + folder.size, 0);
    return { children: kids.length, bytes: total };
  }

  function totalBytes() {
    return Array.from(items.values()).reduce((acc, folder) => acc + folder.size, 0);
  }

  function totalFiles() {
    return Array.from(items.values()).reduce((acc, folder) => acc + folder.files, 0);
  }

  function renderParent(folder) {
    return parentLabel(folder.parent);
  }

  return { lookup, add, remove, update, count, entries, childStats,
    totalBytes, totalFiles, renderParent };
}

module.exports = { createRegistry };
