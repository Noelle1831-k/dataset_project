'use strict';

/** Predicate filtering, multi-key sorting and top-K leaderboard ranking. */

const { decodeInt, decodeMode } = require('./lexer');

const NUMERIC_KEYS = ['contrast', 'scale', 'seed', 'octaves'];
const SORT_KEYS = ['id'].concat(NUMERIC_KEYS);

function blankCriteria() {
  return {
    blend: null,
    tiling: null,
    min_contrast: null,
    max_contrast: null,
    sort: 'id',
    order: 'asc',
    limit: 0,
  };
}

function collectCriteria(fields) {
  const crit = blankCriteria();
  for (const key of ['blend', 'tiling', 'sort', 'order']) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) {
      continue;
    }
    const decoded = decodeMode(key, fields[key]);
    if (decoded.err !== null) {
      return { crit: null, err: decoded.err };
    }
    crit[key] = key === 'sort' || key === 'order' ? decoded.value.toLowerCase() : decoded.value;
  }
  for (const key of ['min_contrast', 'max_contrast', 'limit']) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) {
      continue;
    }
    const decoded = decodeInt(key, fields[key]);
    if (decoded.err !== null) {
      return { crit: null, err: decoded.err };
    }
    crit[key] = decoded.value;
  }
  if (crit.min_contrast !== null && crit.max_contrast !== null
      && crit.min_contrast > crit.max_contrast) {
    return { crit: null, err: 'ARG' };
  }
  return { crit, err: null };
}

function matches(tex, crit) {
  if (crit.blend !== null && tex.blend !== crit.blend) {
    return false;
  }
  if (crit.tiling !== null && tex.tiling !== crit.tiling) {
    return false;
  }
  if (crit.min_contrast !== null && tex.contrast < crit.min_contrast) {
    return false;
  }
  if (crit.max_contrast !== null && tex.contrast > crit.max_contrast) {
    return false;
  }
  return true;
}

function compareIds(a, b) {
  if (a.tid < b.tid) {
    return -1;
  }
  if (a.tid > b.tid) {
    return 1;
  }
  return 0;
}

function sortItems(items, key, order) {
  const copy = items.slice();
  if (key === 'id') {
    copy.sort(compareIds);
    if (order === 'desc') {
      copy.reverse();
    }
    return copy;
  }
  const descending = order === 'desc';
  copy.sort((a, b) => {
    if (a[key] !== b[key]) {
      return descending ? b[key] - a[key] : a[key] - b[key];
    }
    return compareIds(a, b);
  });
  return copy;
}

function select(registry, crit) {
  const filtered = registry.values().filter((tex) => matches(tex, crit));
  const ordered = sortItems(filtered, crit.sort, crit.order);
  if (crit.limit > 0) {
    return ordered.slice(0, crit.limit);
  }
  return ordered;
}

function topK(registry, key, k) {
  const ordered = sortItems(registry.values(), key, 'desc');
  return ordered.slice(0, k);
}

function describe(crit) {
  const parts = [];
  for (const key of ['blend', 'tiling', 'min_contrast', 'max_contrast', 'sort', 'order', 'limit']) {
    if (crit[key] !== null && crit[key] !== 0 && crit[key] !== 'id' && crit[key] !== 'asc') {
      parts.push(key + '=' + crit[key]);
    }
  }
  return parts.length > 0 ? parts.join(' ') : 'none';
}

module.exports = { NUMERIC_KEYS, SORT_KEYS, blankCriteria, collectCriteria, describe, matches, select, sortItems, topK };
