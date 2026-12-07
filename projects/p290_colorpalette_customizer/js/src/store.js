const MAX_PALETTES = 16;
const MAX_COLORS = 64;
const MAX_HISTORY = 32;

function createStore() {
  return { palettes: [], history: [] };
}

function findPalette(store, id) {
  let index = 0;
  while (index < store.palettes.length) {
    const palette = store.palettes[index];
    if (palette.id === id) {
      return palette;
    }
    index += 1;
  }
  return null;
}

function paletteCount(store) {
  return store.palettes.length;
}

function createPalette(store, id, name) {
  const palette = { id: id, name: name, colors: [] };
  store.palettes.push(palette);
  return palette;
}

function appendColor(palette, color) {
  if (palette.colors.length >= MAX_COLORS) {
    return -1;
  }
  palette.colors.push(color);
  return palette.colors.length - 1;
}

module.exports = {
  MAX_PALETTES,
  MAX_COLORS,
  MAX_HISTORY,
  createStore,
  findPalette,
  paletteCount,
  createPalette,
  appendColor,
};
