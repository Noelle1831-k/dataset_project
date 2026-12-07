"use strict";

function medianSize(sizes) {
  if (sizes.length === 0) {
    return 0;
  }
  const ordered = sizes.slice().sort((a, b) => a - b);
  const n = ordered.length;
  if (n % 2 === 1) {
    return ordered[Math.floor(n / 2)];
  }
  const low = ordered[n / 2 - 1];
  const high = ordered[n / 2];
  return Math.floor((low + high) / 2);
}

function compute(store) {
  const rows = store.live();
  let total = 0;
  let maximum = 0;
  const sizes = [];
  const folders = new Set();
  for (const entry of rows) {
    total += entry.size;
    sizes.push(entry.size);
    if (entry.size > maximum) {
      maximum = entry.size;
    }
    folders.add(entry.folder);
  }
  const count = rows.length;
  const mean = count > 0 ? Math.floor(total / count) : 0;
  return {
    total: total,
    count: count,
    max: maximum,
    mean: mean,
    median: medianSize(sizes),
    dirs: folders.size,
  };
}

function statsLine(store) {
  const data = compute(store);
  return "OK " + data.total + " " + data.count + " " + data.max + " " +
    data.mean + " " + data.median + " " + data.dirs;
}

function groupDirs(store) {
  const groups = new Map();
  for (const entry of store.live()) {
    if (groups.has(entry.folder)) {
      const slot = groups.get(entry.folder);
      slot[0] += 1;
      slot[1] += entry.size;
    } else {
      groups.set(entry.folder, [1, entry.size]);
    }
  }
  const report = [];
  for (const folder of groups.keys()) {
    const slot = groups.get(folder);
    const avg = slot[0] > 0 ? Math.floor(slot[1] / slot[0]) : 0;
    report.push([folder, slot[0], slot[1], avg]);
  }
  report.sort((left, right) => {
    if (left[2] !== right[2]) {
      return left[2] > right[2] ? -1 : 1;
    }
    return left[0] < right[0] ? -1 : left[0] > right[0] ? 1 : 0;
  });
  return report;
}

function dirsLines(store) {
  const report = groupDirs(store);
  const lines = ["OK " + report.length];
  for (const row of report) {
    lines.push(row[0] + " " + row[1] + " " + row[2] + " " + row[3]);
  }
  return lines;
}

module.exports = { medianSize, compute, statsLine, groupDirs, dirsLines };
