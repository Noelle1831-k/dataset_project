const parser = require("./parser");
const history = require("./history");
const query = require("./query");
const storeModule = require("./store");

function clampChannel(value) {
  if (value < 0) {
    return 0;
  }
  if (value > 255) {
    return 255;
  }
  return value;
}

function scaleSigned(value, factor) {
  if (value < 0) {
    return -Math.floor(((-value) * factor) / 100);
  }
  return Math.floor((value * factor) / 100);
}

function adjustColor(color, satDelta, brightDelta, contrastDelta) {
  const gray = Math.floor((color.r + color.g + color.b) / 3);
  const satFactor = 100 + satDelta;
  let r = clampChannel(gray + scaleSigned(color.r - gray, satFactor));
  let g = clampChannel(gray + scaleSigned(color.g - gray, satFactor));
  let b = clampChannel(gray + scaleSigned(color.b - gray, satFactor));
  const brightFactor = 100 + brightDelta;
  r = clampChannel(scaleSigned(r, brightFactor));
  g = clampChannel(scaleSigned(g, brightFactor));
  b = clampChannel(scaleSigned(b, brightFactor));
  const contrastFactor = 100 + contrastDelta;
  r = clampChannel(128 + scaleSigned(r - 128, contrastFactor));
  g = clampChannel(128 + scaleSigned(g - 128, contrastFactor));
  b = clampChannel(128 + scaleSigned(b - 128, contrastFactor));
  return { r: r, g: g, b: b };
}

function paletteCreate(store, id, name) {
  if (!parser.validId(id) || !parser.validName(name)) {
    return "ERR SYNTAX";
  }
  if (storeModule.findPalette(store, id) !== null) {
    return "ERR EXISTS";
  }
  if (storeModule.paletteCount(store) >= storeModule.MAX_PALETTES) {
    return "ERR CAPACITY";
  }
  history.record(store);
  storeModule.createPalette(store, id, name);
  return "OK PAL " + id;
}

function swatchAdd(store, id, hexText) {
  const palette = storeModule.findPalette(store, id);
  if (palette === null) {
    return "ERR NOTFOUND";
  }
  const rgb = parser.parseHex(hexText);
  if (rgb === null) {
    return "ERR SYNTAX";
  }
  if (query.hasColor(palette.colors, rgb[0], rgb[1], rgb[2])) {
    return "ERR DUP";
  }
  if (palette.colors.length >= storeModule.MAX_COLORS) {
    return "ERR CAPACITY";
  }
  history.record(store);
  const index = storeModule.appendColor(palette, { r: rgb[0], g: rgb[1], b: rgb[2] });
  return "OK ADD " + id + " " + index + " " + parser.formatHex(rgb[0], rgb[1], rgb[2]);
}

function swatchAdjust(store, id, indexText, satText, brightText, contrastText) {
  const palette = storeModule.findPalette(store, id);
  if (palette === null) {
    return "ERR NOTFOUND";
  }
  const index = parser.parseInteger(indexText);
  const sat = parser.parseInteger(satText);
  const bright = parser.parseInteger(brightText);
  const contrast = parser.parseInteger(contrastText);
  if (index === null || sat === null || bright === null || contrast === null) {
    return "ERR SYNTAX";
  }
  if (!parser.inRange(index, 0, palette.colors.length - 1)) {
    return "ERR RANGE";
  }
  if (!parser.inRange(sat, -100, 100)) {
    return "ERR RANGE";
  }
  if (!parser.inRange(bright, -100, 100) || !parser.inRange(contrast, -100, 100)) {
    return "ERR RANGE";
  }
  history.record(store);
  const tuned = adjustColor(palette.colors[index], sat, bright, contrast);
  palette.colors[index] = tuned;
  return "OK ADJUST " + id + " " + index + " " + parser.formatHex(tuned.r, tuned.g, tuned.b);
}

function swatchMix(store, id, leftText, rightText, percentText) {
  const palette = storeModule.findPalette(store, id);
  if (palette === null) {
    return "ERR NOTFOUND";
  }
  const left = parser.parseInteger(leftText);
  const right = parser.parseInteger(rightText);
  const percent = parser.parseInteger(percentText);
  if (left === null || right === null || percent === null) {
    return "ERR SYNTAX";
  }
  if (!parser.inRange(left, 0, palette.colors.length - 1)) {
    return "ERR RANGE";
  }
  if (!parser.inRange(right, 0, palette.colors.length - 1)) {
    return "ERR RANGE";
  }
  if (!parser.inRange(percent, 0, 100)) {
    return "ERR RANGE";
  }
  if (palette.colors.length >= storeModule.MAX_COLORS) {
    return "ERR CAPACITY";
  }
  history.record(store);
  const a = palette.colors[left];
  const b = palette.colors[right];
  const r = Math.floor((a.r * (100 - percent) + b.r * percent) / 100);
  const g = Math.floor((a.g * (100 - percent) + b.g * percent) / 100);
  const blue = Math.floor((a.b * (100 - percent) + b.b * percent) / 100);
  const index = storeModule.appendColor(palette, { r: r, g: g, b: blue });
  return "OK MIX " + id + " " + index + " " + parser.formatHex(r, g, blue);
}

module.exports = { clampChannel, scaleSigned, adjustColor, paletteCreate, swatchAdd, swatchAdjust, swatchMix };
