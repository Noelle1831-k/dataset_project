'use strict';

/** Line tokenizer plus typed numeric/token decoders and syntax validators. */

const MAX_TOKENS = 32;

const MODE_TABLES = {
  blend: ['NORMAL', 'ADD', 'MULTIPLY', 'OVERLAY'],
  tiling: ['CLAMP', 'SEAMLESS'],
  order: ['ASC', 'DESC'],
  sort: ['ID', 'CONTRAST', 'SCALE', 'SEED', 'OCTAVES'],
  key: ['CONTRAST', 'SCALE', 'OCTAVES', 'SEED'],
  mode: ['ALL'],
};

const BOUNDS = {
  seed: [0, 65535],
  scale: [1, 64],
  octaves: [1, 8],
  contrast: [0, 100],
  min_contrast: [0, 100],
  max_contrast: [0, 100],
  limit: [1, 500],
  top: [1, 50],
  steps: [1, 50],
};

const COMMAND_KEYS = {
  DEFINE: ['id', 'seed', 'scale', 'octaves', 'contrast', 'blend', 'tiling'],
  UPDATE: ['id', 'seed', 'scale', 'octaves', 'contrast', 'blend', 'tiling'],
  REMOVE: ['id'],
  FILTER: ['blend', 'tiling', 'min_contrast', 'max_contrast', 'sort', 'order', 'limit'],
  LEADERBOARD: ['key', 'top'],
  REPORT: ['id', 'mode'],
  ROLLBACK: ['steps'],
};

function tokenize(line) {
  const raw = line.trim();
  if (raw === '') {
    return [];
  }
  return raw.split(/\s+/).slice(0, MAX_TOKENS);
}

function isIdent(tok) {
  if (typeof tok !== 'string') {
    return false;
  }
  return /^[a-z][a-z0-9_]{0,23}$/.test(tok);
}

function toInt(text) {
  if (typeof text !== 'string' || text === '' || !/^-?\d{1,12}$/.test(text)) {
    return null;
  }
  return Number(text);
}

function parsePairs(tokens) {
  const pairs = {};
  for (const tok of tokens) {
    const eq = tok.indexOf('=');
    if (eq <= 0 || eq === tok.length - 1) {
      return { pairs: null, err: 'SYNTAX' };
    }
    const key = tok.slice(0, eq);
    const val = tok.slice(eq + 1);
    if (val.indexOf('=') >= 0 || key !== key.toLowerCase()) {
      return { pairs: null, err: 'SYNTAX' };
    }
    if (Object.prototype.hasOwnProperty.call(pairs, key)) {
      return { pairs: null, err: 'ARG' };
    }
    pairs[key] = val;
  }
  return { pairs, err: null };
}

function checkKeys(cmd, pairs) {
  const allowed = COMMAND_KEYS[cmd];
  if (allowed === undefined) {
    return 'SYNTAX';
  }
  for (const key of Object.keys(pairs)) {
    if (!allowed.includes(key)) {
      return 'SYNTAX';
    }
  }
  return null;
}

function inBounds(name, value) {
  const range = BOUNDS[name];
  return value >= range[0] && value <= range[1];
}

function decodeInt(name, raw) {
  const value = toInt(raw);
  if (value === null) {
    return { value: null, err: 'ARG' };
  }
  if (!inBounds(name, value)) {
    return { value: null, err: 'BOUNDS' };
  }
  return { value, err: null };
}

function decodeMode(name, raw) {
  const table = MODE_TABLES[name];
  const upper = String(raw).toUpperCase();
  if (table.includes(upper)) {
    return { value: upper, err: null };
  }
  return { value: null, err: 'ARG' };
}

module.exports = {
  BOUNDS,
  COMMAND_KEYS,
  MODE_TABLES,
  checkKeys,
  decodeInt,
  decodeMode,
  inBounds,
  isIdent,
  parsePairs,
  toInt,
  tokenize,
};
