"use strict";

function compareIds(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function createRegistry() {
  const palettes = new Map();
  return {
    add(palette) {
      palettes.set(palette.pid, palette);
    },
    get(pid) {
      return palettes.get(pid);
    },
    has(pid) {
      return palettes.has(pid);
    },
    remove(pid) {
      palettes.delete(pid);
    },
    values() {
      return Array.from(palettes.values());
    },
    ids() {
      return Array.from(palettes.keys()).sort(compareIds);
    },
    size() {
      return palettes.size;
    },
    totalColors() {
      let total = 0;
      for (const palette of palettes.values()) total += palette.colors.length;
      return total;
    },
  };
}

module.exports = { compareIds, createRegistry };
