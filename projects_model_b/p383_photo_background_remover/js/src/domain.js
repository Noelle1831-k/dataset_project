// Domain entities, constants and raster invariants.

const MAX_DIM = 32;
const TRANSPARENT = -1;
const COLOR_MIN = 0;
const COLOR_MAX = 255;
const MODES = ["CUTOUT", "REFINE", "REPLACE"];

const ERR_SYNTAX = "ERR SYNTAX";
const ERR_BAD_ARG = "ERR BAD_ARG";
const ERR_DUP_ID = "ERR DUP_ID";
const ERR_NO_PHOTO = "ERR NO_PHOTO";
const ERR_NO_HISTORY = "ERR NO_HISTORY";
const ERR_BAD_MODE = "ERR BAD_MODE";
const ERR_BAD_FILTER = "ERR BAD_FILTER";

function validDimension(value) {
  return value !== null && value >= 1 && value <= MAX_DIM;
}

function validColor(value) {
  return value !== null && value >= COLOR_MIN && value <= COLOR_MAX;
}

function modeOf(text) {
  if (text === undefined || text === null) {
    return null;
  }
  const upper = text.toUpperCase();
  return MODES.indexOf(upper) >= 0 ? upper : null;
}

function createPhoto(pid, w, h, bg) {
  const pixels = w * h;
  const colors = [];
  const masks = [];
  for (let i = 0; i < pixels; i += 1) {
    colors.push(bg);
    masks.push(0);
  }
  return {
    pid,
    w,
    h,
    colors,
    masks,
    version: 0,
    index(x, y) {
      return y * this.w + x;
    },
    inside(x, y) {
      return x >= 0 && x < this.w && y >= 0 && y < this.h;
    },
  };
}

function checkInvariants(photo) {
  if (photo.colors.length !== photo.w * photo.h) {
    return false;
  }
  if (photo.masks.length !== photo.w * photo.h) {
    return false;
  }
  return photo.masks.every((value) => value === 0 || value === 1);
}

module.exports = {
  MAX_DIM,
  TRANSPARENT,
  COLOR_MIN,
  COLOR_MAX,
  MODES,
  ERR_SYNTAX,
  ERR_BAD_ARG,
  ERR_DUP_ID,
  ERR_NO_PHOTO,
  ERR_NO_HISTORY,
  ERR_BAD_MODE,
  ERR_BAD_FILTER,
  validDimension,
  validColor,
  modeOf,
  createPhoto,
  checkInvariants,
};
