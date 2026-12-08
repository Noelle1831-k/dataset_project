"use strict";

function createRegistry() {
  const items = new Map();
  let mutations = 0;

  function contains(id) {
    return items.has(id);
  }

  function get(id) {
    return items.get(id) || undefined;
  }

  function put(track) {
    mutations += 1;
    items.set(track.id, track);
  }

  function remove(id) {
    if (!items.has(id)) return undefined;
    mutations += 1;
    const track = items.get(id);
    items.delete(id);
    return track;
  }

  function count() {
    return items.size;
  }

  function all() {
    return Array.from(items.values());
  }

  function exportState() {
    return Array.from(items.values()).map((track) => ({ ...track }));
  }

  function restoreState(state) {
    items.clear();
    for (const track of state) items.set(track.id, { ...track });
    mutations += 1;
  }

  return { contains, get, put, remove, count, all, exportState, restoreState,
    mutationCount: () => mutations };
}

module.exports = { createRegistry };
