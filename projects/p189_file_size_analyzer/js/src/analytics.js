"use strict";

function medianSize(sizes) {
  if (sizes.length === 0) {
    return 0;
  }
  const ordered = sizes.slice().sort((a, b) => a - b);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function cmdStats(store, args) {
  if (args.length > 0) {
    return ["ERR BAD_ARG"];
  }
  const count = store.count();
  if (count === 0) {
    return ["OK count=0 total=0 mean=0 median=0 max=0 min=0"];
  }
  const total = store.totalBytes();
  const mean = Math.floor(total / count);
  const sizes = store.sizes();
  const median = medianSize(sizes);
  let largest = sizes[0];
  let smallest = sizes[0];
  for (const size of sizes) {
    if (size > largest) {
      largest = size;
    }
    if (size < smallest) {
      smallest = size;
    }
  }
  return ["OK count=" + count + " total=" + total + " mean=" + mean +
    " median=" + median + " max=" + largest + " min=" + smallest];
}

function extTable(store) {
  const table = new Map();
  for (const record of store.allRecords()) {
    const ext = record.ext;
    if (!table.has(ext)) {
      table.set(ext, { count: 0, total: 0 });
    }
    const row = table.get(ext);
    row.count += 1;
    row.total += record.size;
  }
  return table;
}

function extRows(store) {
  const table = extTable(store);
  const rows = [];
  for (const [ext, row] of table) {
    rows.push({ total: row.total, ext: ext, count: row.count });
  }
  rows.sort((a, b) => {
    if (a.total !== b.total) {
      return b.total - a.total;
    }
    return a.ext < b.ext ? -1 : a.ext > b.ext ? 1 : 0;
  });
  return rows;
}

function cmdExt(store, args) {
  if (args.length > 0) {
    return ["ERR BAD_ARG"];
  }
  const rows = extRows(store);
  const lines = ["OK " + rows.length];
  for (const row of rows) {
    lines.push(row.ext + " " + row.count + " " + row.total);
  }
  return lines;
}

function summary(store) {
  const count = store.count();
  const total = store.totalBytes();
  if (count === 0) {
    return "empty total=0";
  }
  return "files=" + count + " total=" + total + " avg=" + Math.floor(total / count);
}

module.exports = { medianSize, cmdStats, extTable, extRows, cmdExt, summary };
