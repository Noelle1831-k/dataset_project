// Domain entities, mosaic modes and deterministic fit scoring.
const MODE_LUMA = 0;
const MODE_RGB = 1;
const MODE_MIX = 2;
const MODE_NAMES = { 0: "LUMA", 1: "RGB", 2: "MIX" };
const MAX_DELTA = 765;

function makeTile(tid, r, g, b, stock) {
  return { tid, r, g, b, stock };
}

function makeMosaic(mid, cols, rows, mode) {
  const cells = new Array(cols * rows).fill(null);
  return { mid, cols, rows, mode, cells };
}

function cellTarget(cols, rows, index) {
  const r = (index * 37 + cols * 11) % 256;
  const g = (index * 59 + rows * 7) % 256;
  const b = (index * 97 + (cols + rows) * 13) % 256;
  return [r, g, b];
}

function luma(rgb) {
  return Math.floor((299 * rgb[0] + 587 * rgb[1] + 114 * rgb[2]) / 1000);
}

function deltaRgb(target, colour) {
  return Math.abs(target[0] - colour[0]) +
    Math.abs(target[1] - colour[1]) +
    Math.abs(target[2] - colour[2]);
}

function channelFit(target, colour) {
  const delta = deltaRgb(target, colour);
  return Math.max(0, 10000 - Math.floor(delta * 10000 / MAX_DELTA));
}

function lumaFit(target, colour) {
  const diff = Math.abs(luma(target) - luma(colour));
  return Math.max(0, 10000 - Math.floor(diff * 10000 / 255));
}

function fitBp(mode, target, colour) {
  if (mode === MODE_LUMA) {
    return lumaFit(target, colour);
  }
  if (mode === MODE_MIX) {
    return Math.floor((lumaFit(target, colour) +
      channelFit(target, colour)) / 2);
  }
  return channelFit(target, colour);
}

function tileRgb(tile) {
  return [tile.r, tile.g, tile.b];
}

module.exports = {
  MODE_LUMA, MODE_RGB, MODE_MIX, MODE_NAMES,
  makeTile, makeMosaic, cellTarget, luma,
  deltaRgb, channelFit, lumaFit, fitBp, tileRgb,
};
