"use strict";

const { ALERT_BYTES, depthOf } = require("./domain");

function computeReport(registry) {
  const items = registry.entries();
  const count = items.length;
  const totalBytes = registry.totalBytes();
  const totalFiles = registry.totalFiles();
  const mean = count === 0 ? 0 : Math.floor(totalBytes / count);
  let median = 0;
  let maxId = "-";
  let maxBytes = 0;
  if (count > 0) {
    const sizes = items.map((folder) => folder.size).sort((a, b) => a - b);
    median = sizes[Math.floor((count - 1) / 2)];
    const top = items.slice().sort((left, right) => {
      if (left.size !== right.size) {
        return right.size - left.size;
      }
      return left.fid < right.fid ? -1 : 1;
    })[0];
    maxId = top.fid;
    maxBytes = top.size;
  }
  const big = items.filter((folder) => folder.size >= ALERT_BYTES).length;
  return { count, totalBytes, totalFiles, mean, median, maxId, maxBytes, big };
}

function renderFilter(rows, registry) {
  const lines = [`OK FILTER matched=${rows.length}`];
  for (const folder of rows) {
    lines.push(`F id=${folder.fid} size=${folder.size} files=${folder.files} parent=${registry.renderParent(folder)}`);
  }
  return lines;
}

function renderLeaderboard(ranked, limit) {
  const lines = [`OK LEADERBOARD k=${limit} returned=${ranked.length}`];
  for (const entry of ranked) {
    lines.push(`L rank=${entry.rank} id=${entry.folder.fid} size=${entry.folder.size} files=${entry.folder.files} share_bp=${entry.share}`);
  }
  return lines;
}

function renderReport(registry) {
  const report = computeReport(registry);
  return [`OK REPORT count=${report.count} bytes=${report.totalBytes} files=${report.totalFiles} `
    + `mean_bytes=${report.mean} median_bytes=${report.median} max_id=${report.maxId} `
    + `max_bytes=${report.maxBytes} big=${report.big}`];
}

function renderInspect(folder, registry) {
  const stats = registry.childStats(folder.fid);
  const depth = depthOf(registry.lookup, folder.parent);
  return [`OK INSPECT id=${folder.fid} size=${folder.size} files=${folder.files} `
    + `parent=${folder.parent} children=${stats.children} child_bytes=${stats.bytes} depth=${depth}`];
}

module.exports = { computeReport, renderFilter, renderLeaderboard, renderReport, renderInspect };
