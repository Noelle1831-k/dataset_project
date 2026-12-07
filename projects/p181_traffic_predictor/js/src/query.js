"use strict";

const parser = require("./parser");
const store = require("./store");

function find(st, token) {
  const sid = parser.parseInteger(token);
  if (sid === null) {
    return { seg: null, err: "ERR TYPE" };
  }
  const seg = store.get(st, sid);
  if (seg === null) {
    return { seg: null, err: "ERR NOTFOUND" };
  }
  return { seg, err: null };
}

function matches(seg, cls, minLen, maxLen) {
  if (cls !== null && seg.cls !== cls) {
    return false;
  }
  if (seg.lengthM < minLen) {
    return false;
  }
  if (seg.lengthM > maxLen) {
    return false;
  }
  return true;
}

function before(left, right) {
  if (left.lengthM !== right.lengthM) {
    return left.lengthM < right.lengthM;
  }
  return left.sid < right.sid;
}

function sortByLength(segs) {
  const arr = segs.slice();
  let i = 1;
  while (i < arr.length) {
    const cur = arr[i];
    let j = i - 1;
    while (j >= 0 && !before(arr[j], cur)) {
      arr[j + 1] = arr[j];
      j -= 1;
    }
    arr[j + 1] = cur;
    i += 1;
  }
  return arr;
}

function observedHours(seg) {
  const rows = [];
  let hour = 0;
  while (hour < 24) {
    const slot = store.slotOf(seg, hour);
    if (slot !== null) {
      rows.push([hour, slot]);
    }
    hour += 1;
  }
  return rows;
}

function formatSeg(seg) {
  return "SEG " + seg.sid + " " + seg.name + " " + seg.cls + " " + seg.lanes + " " + seg.lengthM;
}

function cmdQuery(st, tokens) {
  let cls = null;
  if (tokens[1] !== "*") {
    cls = parser.parseClass(tokens[1]);
    if (cls === null) {
      return "ERR TYPE";
    }
  }
  const minLen = parser.parseBounded(tokens[2], 0, parser.MAX_ID);
  if (minLen.err !== null) {
    return minLen.err;
  }
  const maxLen = parser.parseBounded(tokens[3], 0, parser.MAX_ID);
  if (maxLen.err !== null) {
    return maxLen.err;
  }
  if (minLen.value > maxLen.value) {
    return "ERR RANGE";
  }
  const hits = [];
  const segs = store.allSegments(st);
  for (let i = 0; i < segs.length; i += 1) {
    if (matches(segs[i], cls, minLen.value, maxLen.value)) {
      hits.push(segs[i]);
    }
  }
  const ordered = sortByLength(hits);
  const lines = ordered.map((seg) => formatSeg(seg));
  lines.push("TOTAL " + ordered.length);
  return lines.join("\n");
}

module.exports = { find, matches, before, sortByLength, observedHours, formatSeg, cmdQuery };
