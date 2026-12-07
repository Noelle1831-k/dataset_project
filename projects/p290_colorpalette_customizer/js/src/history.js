const { MAX_HISTORY } = require("./store");

function copyColor(color) {
  return { r: color.r, g: color.g, b: color.b };
}

function capture(store) {
  return {
    palettes: store.palettes.map((palette) => ({
      id: palette.id,
      name: palette.name,
      colors: palette.colors.map(copyColor),
    })),
  };
}

function record(store) {
  if (store.history.length >= MAX_HISTORY) {
    store.history.shift();
  }
  store.history.push(capture(store));
}

function restore(store) {
  if (store.history.length === 0) {
    return false;
  }
  const snapshot = store.history.pop();
  store.palettes = snapshot.palettes.map((palette) => ({
    id: palette.id,
    name: palette.name,
    colors: palette.colors.map(copyColor),
  }));
  return true;
}

module.exports = { capture, record, restore };
