"use strict";

const { effectiveSize, recordArea } = require("./domain");

function matchesRecord(record, fmt, minW, minH) {
  const [width, height] = effectiveSize(record);
  if (fmt !== "ANY" && record.fmt !== fmt) {
    return false;
  }
  if (width < minW || height < minH) {
    return false;
  }
  return true;
}

function filterRecords(records, fmt, minW, minH) {
  const rows = [];
  for (const record of records) {
    if (matchesRecord(record, fmt, minW, minH)) {
      rows.push(record);
    }
  }
  rows.sort((left, right) => {
    const delta = recordArea(right) - recordArea(left);
    if (delta !== 0) {
      return delta;
    }
    return left.ident < right.ident ? -1 : left.ident > right.ident ? 1 : 0;
  });
  return rows;
}

function leaderboard(records, limit) {
  const rows = filterRecords(records, "ANY", 0, 0);
  return rows.slice(0, limit);
}

module.exports = { matchesRecord, filterRecords, leaderboard };
