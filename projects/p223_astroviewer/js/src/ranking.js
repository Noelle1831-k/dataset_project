"use strict";

const { idiv } = require("./store");

function recSortKey(a, b) {
  if (a.mag !== b.mag) {
    return a.mag - b.mag;
  }
  return a.id - b.id;
}

function rank(catalog, k) {
  if (k <= 0) {
    return [];
  }
  const rows = [];
  const ids = catalog.ids();
  for (let i = 0; i < ids.length; i += 1) {
    const obj = catalog.find(ids[i]);
    if (obj !== null) {
      rows.push(obj);
    }
  }
  rows.sort(recSortKey);
  const limited = k < rows.length ? rows.slice(0, k) : rows;
  return limited.map((row) => row.id);
}

function topBy(catalog, keyName, limit) {
  const rows = [];
  const ids = catalog.ids();
  for (let i = 0; i < ids.length; i += 1) {
    const obj = catalog.find(ids[i]);
    if (obj !== null) {
      rows.push([obj[keyName], obj.id]);
    }
  }
  rows.sort((a, b) => (a[0] === b[0] ? a[1] - b[1] : a[0] - b[0]));
  const limited = limit >= 0 && limit < rows.length ? rows.slice(0, limit) : rows;
  return limited.map((pair) => pair[1]);
}

function brightnessBand(rows, loMag, hiMag) {
  const out = [];
  for (let i = 0; i < rows.length; i += 1) {
    if (rows[i][1] < loMag) {
      continue;
    }
    if (rows[i][1] > hiMag) {
      continue;
    }
    out.push(rows[i][0]);
  }
  return out;
}

function spread(catalog) {
  const ids = catalog.ids();
  if (ids.length === 0) {
    return 0;
  }
  let lo = null;
  let hi = null;
  for (let i = 0; i < ids.length; i += 1) {
    const obj = catalog.find(ids[i]);
    if (obj === null) {
      continue;
    }
    if (lo === null || obj.mag < lo) {
      lo = obj.mag;
    }
    if (hi === null || obj.mag > hi) {
      hi = obj.mag;
    }
  }
  if (lo === null) {
    return 0;
  }
  return idiv(hi - lo, 1);
}

module.exports = { recSortKey, rank, topBy, brightnessBand, spread };
