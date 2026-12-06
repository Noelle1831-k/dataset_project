"use strict";

const { lower, startsWith } = require("./parser");
const { idiv, normalizeDeg } = require("./store");

const SCALE = 1000000;
const DEG = 1000;

function sinScaled(angleMdeg) {
  let x = normalizeDeg(angleMdeg, 360000);
  let sign = 1;
  if (x >= 180000) {
    x -= 180000;
    sign = -1;
  }
  const deg = Math.floor(x / DEG);
  const f = deg * (180 - deg);
  const num = 4 * f * SCALE;
  const den = 40500 - f;
  return sign * Math.floor(num / den);
}

function cosScaled(angleMdeg) {
  return sinScaled(angleMdeg + 90000);
}

function hourAngle(lstMdeg, raMdeg) {
  let diff = normalizeDeg(lstMdeg - raMdeg, 360000);
  if (diff > 180000) {
    diff -= 360000;
  }
  return diff;
}

function altitudeMdeg(observer, obj) {
  const ha = hourAngle(observer.lstMdeg(), obj.ra);
  const termA = idiv(sinScaled(obj.dec) * sinScaled(observer.lat), SCALE);
  let termB = idiv(cosScaled(obj.dec) * cosScaled(observer.lat), SCALE);
  termB = idiv(termB * cosScaled(ha), SCALE);
  const sinAlt = termA + termB;
  return idiv(sinAlt * 57296, SCALE);
}

function matches(obj, needle) {
  if (startsWith(lower(obj.name), needle)) {
    return true;
  }
  if (startsWith(lower(obj.const), needle)) {
    return true;
  }
  if (lower(obj.kind) === needle) {
    return true;
  }
  return false;
}

function search(catalog, token) {
  const needle = lower(token);
  const hits = [];
  const ids = catalog.ids();
  for (let i = 0; i < ids.length; i += 1) {
    const obj = catalog.find(ids[i]);
    if (obj === null) {
      continue;
    }
    if (matches(obj, needle)) {
      hits.push(ids[i]);
    }
  }
  return hits;
}

function visible(catalog, observer, minAlt, maxMag) {
  const rows = [];
  const ids = catalog.ids();
  for (let i = 0; i < ids.length; i += 1) {
    const obj = catalog.find(ids[i]);
    if (obj === null) {
      continue;
    }
    if (obj.mag > maxMag) {
      continue;
    }
    const alt = altitudeMdeg(observer, obj);
    if (alt < minAlt) {
      continue;
    }
    rows.push({ id: ids[i], alt });
  }
  rows.sort((a, b) => (a.alt === b.alt ? a.id - b.id : b.alt - a.alt));
  return rows.map((row) => row.id);
}

module.exports = { sinScaled, cosScaled, hourAngle, altitudeMdeg, matches, search, visible };
