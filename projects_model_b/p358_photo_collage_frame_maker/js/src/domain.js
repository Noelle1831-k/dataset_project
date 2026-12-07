"use strict";
const BORDER = { NONE: 0, OAK: 8, GOLD: 12, FILM: 16, LINEN: 20 };
const CANVAS = 12000;
const MAX_ITEMS = 128;

function frameBorder(frame) {
  return BORDER[frame];
}

function outerDims(photo) {
  let width = Math.floor((photo.native_w * photo.scale_bp + 9999) / 10000);
  let height = Math.floor((photo.native_h * photo.scale_bp + 9999) / 10000);
  const border = frameBorder(photo.frame);
  width += 2 * border;
  height += 2 * border;
  if (photo.rotation === 90 || photo.rotation === 270) {
    [width, height] = [height, width];
  }
  return [width, height, width * height];
}

function visibleArea(photo) {
  if (!photo.placed) return 0;
  const [width, height] = outerDims(photo);
  const left = Math.max(0, photo.x);
  const top = Math.max(0, photo.y);
  const right = Math.min(CANVAS, photo.x + width);
  const bottom = Math.min(CANVAS, photo.y + height);
  if (right <= left || bottom <= top) return 0;
  return (right - left) * (bottom - top);
}

module.exports = { BORDER, CANVAS, MAX_ITEMS, frameBorder, outerDims, visibleArea };
