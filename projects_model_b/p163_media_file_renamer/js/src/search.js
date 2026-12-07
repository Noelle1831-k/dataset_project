"use strict";
// Predicate scans, deterministic multi-key sorting and top-K rendering.
function compareRecords(left, right, sortKey, order) {
  let leftValue;
  let rightValue;
  if (sortKey === "size") {
    leftValue = left.size;
    rightValue = right.size;
  } else if (sortKey === "kind") {
    leftValue = left.kind;
    rightValue = right.kind;
  } else if (sortKey === "name") {
    leftValue = left.name;
    rightValue = right.name;
  } else {
    leftValue = left.fid;
    rightValue = right.fid;
  }
  if (leftValue < rightValue) {
    return order === "asc" ? -1 : 1;
  }
  if (leftValue > rightValue) {
    return order === "asc" ? 1 : -1;
  }
  if (left.fid < right.fid) return -1;
  if (left.fid > right.fid) return 1;
  return 0;
}

function scan(records, kind, minSize, maxSize, folder, sortKey, order, limit) {
  const matched = [];
  for (let index = 0; index < records.length; index += 1) {
    const record = records[index];
    if (kind !== "all" && record.kind !== kind) continue;
    if (folder !== "all" && record.folder !== folder) continue;
    if (record.size < minSize || record.size > maxSize) continue;
    matched.push(record);
  }
  matched.sort((left, right) => compareRecords(left, right, sortKey, order));
  const shown = matched.slice(0, limit);
  return { rows: shown, total: matched.length };
}

function renderResult(rows, total) {
  const lines = [`RESULT count=${rows.length} total=${total}`];
  for (const record of rows) {
    lines.push(`FILE id=${record.fid} name=${record.name} kind=${record.kind} size=${record.size} folder=${record.folder}`);
  }
  return lines;
}

module.exports = { compareRecords, scan, renderResult };
