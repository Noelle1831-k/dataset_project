"use strict";

const KEYS = ["id", "lines", "chars", "issues"];

function validKey(key) {
  return KEYS.includes(key);
}

function metric(row, key) {
  if (key === "lines") {
    return row.lines;
  }
  if (key === "chars") {
    return row.chars;
  }
  if (key === "issues") {
    return row.issues;
  }
  return 0;
}

function compareId(x, y) {
  if (x.buf.bid < y.buf.bid) {
    return -1;
  }
  if (x.buf.bid > y.buf.bid) {
    return 1;
  }
  return 0;
}

function rank(rows, key) {
  const copy = rows.slice();
  if (key === "id") {
    copy.sort((x, y) => compareId(x, y));
    return copy;
  }
  copy.sort((x, y) => {
    const ax = metric(x, key);
    const ay = metric(y, key);
    if (ax !== ay) {
      return ay - ax;
    }
    return compareId(x, y);
  });
  return copy;
}

function top(rows, key, k) {
  const ordered = rank(rows, key);
  if (k >= ordered.length) {
    return ordered;
  }
  return ordered.slice(0, k);
}

module.exports = { KEYS, validKey, metric, rank, top };
