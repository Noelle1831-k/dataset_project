'use strict';

/** Texture entity factory, mode constants and field invariant checks. */

const { BOUNDS, decodeInt, decodeMode } = require('./lexer');

const BLENDS = ['NORMAL', 'ADD', 'MULTIPLY', 'OVERLAY'];
const TILINGS = ['CLAMP', 'SEAMLESS'];
const INT_FIELDS = ['seed', 'scale', 'octaves', 'contrast'];
const FIELD_ORDER = ['seed', 'scale', 'octaves', 'contrast', 'blend', 'tiling'];

const DEFAULTS = {
  seed: 0,
  scale: 4,
  octaves: 3,
  contrast: 50,
  blend: 'NORMAL',
  tiling: 'CLAMP',
};

function createTexture(tid, seed, scale, octaves, contrast, blend, tiling) {
  return { tid, seed, scale, octaves, contrast, blend, tiling };
}

function cloneTexture(tex) {
  return createTexture(tex.tid, tex.seed, tex.scale, tex.octaves,
    tex.contrast, tex.blend, tex.tiling);
}

function textureKey(tex) {
  return 'id=' + tex.tid + ' blend=' + tex.blend + ' tiling=' + tex.tiling
    + ' scale=' + tex.scale + ' octaves=' + tex.octaves
    + ' contrast=' + tex.contrast + ' seed=' + tex.seed;
}

function decodeField(name, raw) {
  if (INT_FIELDS.includes(name)) {
    return decodeInt(name, raw);
  }
  return decodeMode(name, raw);
}

function buildTexture(tid, fields) {
  const state = Object.assign({}, DEFAULTS);
  for (const key of FIELD_ORDER) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) {
      continue;
    }
    const decoded = decodeField(key, fields[key]);
    if (decoded.err !== null) {
      return { tex: null, err: decoded.err };
    }
    state[key] = decoded.value;
  }
  const tex = createTexture(tid, state.seed, state.scale, state.octaves,
    state.contrast, state.blend, state.tiling);
  return { tex, err: checkInvariants(tex) };
}

function applyFields(tex, fields) {
  const target = cloneTexture(tex);
  for (const key of FIELD_ORDER) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) {
      continue;
    }
    const decoded = decodeField(key, fields[key]);
    if (decoded.err !== null) {
      return { tex: null, err: decoded.err };
    }
    target[key] = decoded.value;
  }
  return { tex: target, err: checkInvariants(target) };
}

function checkInvariants(tex) {
  if (tex.tid.length < 1 || tex.tid.length > 24) {
    return 'ARG';
  }
  for (const name of INT_FIELDS) {
    if (!inRange(name, tex[name])) {
      return 'BOUNDS';
    }
  }
  if (!BLENDS.includes(tex.blend) || !TILINGS.includes(tex.tiling)) {
    return 'ARG';
  }
  return null;
}

function inRange(name, value) {
  const range = BOUNDS[name];
  return value >= range[0] && value <= range[1];
}

module.exports = {
  BLENDS,
  DEFAULTS,
  FIELD_ORDER,
  INT_FIELDS,
  TILINGS,
  applyFields,
  buildTexture,
  checkInvariants,
  cloneTexture,
  createTexture,
  decodeField,
  textureKey,
};
