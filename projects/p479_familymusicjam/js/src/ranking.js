"use strict";

const storeModule = require("./store");

function sortValue(tr, key) {
  if (key === "score") {
    return storeModule.trackScore(tr);
  }
  if (key === "id") {
    return 0;
  }
  return tr[key];
}

function order(rows, key, descending) {
  const copy = rows.slice();
  if (key === "id") {
    copy.sort((a, b) => {
      const cmp = storeModule.compareText(a.id, b.id);
      return descending ? -cmp : cmp;
    });
    return copy;
  }
  const sign = descending ? -1 : 1;
  copy.sort((a, b) => {
    const pa = sign * sortValue(a, key);
    const pb = sign * sortValue(b, key);
    if (pa !== pb) {
      return pa - pb;
    }
    return storeModule.compareText(a.id, b.id);
  });
  return copy;
}

function topK(rows, key, k, descending) {
  const ordered = order(rows, key, descending);
  if (k < 0 || k >= ordered.length) {
    return ordered;
  }
  return ordered.slice(0, k);
}

function packLanes(rows) {
  const ordered = rows.slice();
  ordered.sort((a, b) => {
    if (a.start !== b.start) {
      return a.start - b.start;
    }
    return storeModule.compareText(a.id, b.id);
  });
  const lanes = [];
  for (let i = 0; i < ordered.length; i += 1) {
    const tr = ordered[i];
    const start = tr.start;
    const end = start + tr.duration;
    let placed = false;
    let idx = 0;
    while (idx < lanes.length) {
      if (lanes[idx].end <= start) {
        lanes[idx].end = end;
        lanes[idx].rows.push(tr);
        placed = true;
        break;
      }
      idx += 1;
    }
    if (!placed) {
      lanes.push({ end: end, rows: [tr] });
    }
  }
  let span = 0;
  for (let i = 0; i < lanes.length; i += 1) {
    if (lanes[i].end > span) {
      span = lanes[i].end;
    }
  }
  return { lanes: lanes, span: span };
}

module.exports = { sortValue, order, topK, packLanes };
