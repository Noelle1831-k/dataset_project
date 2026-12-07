"use strict";

const { largestEntry } = require("./search");

function medianSize(sizes) {
  const ordered = sizes.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function summarize(entries) {
  const count = entries.length;
  let total = 0;
  for (const entry of entries) {
    total += entry.size;
  }
  if (count === 0) {
    return { entries: 0, total: 0, mean: 0, median: 0, largest: "-" };
  }
  const biggest = largestEntry(entries);
  return {
    entries: count,
    total,
    mean: Math.floor(total / count),
    median: medianSize(entries.map((entry) => entry.size)),
    largest: biggest ? biggest.path : "-",
  };
}

function renderReport(summary) {
  return `OK REPORT entries=${summary.entries} total=${summary.total} mean=${summary.mean} median=${summary.median} largest=${summary.largest}`;
}

function renderItems(title, entries) {
  const lines = [`OK ${title} count=${entries.length}`];
  for (const entry of entries) {
    lines.push(`ITEM path=${entry.path} size=${entry.size} kind=${entry.kind}`);
  }
  return lines.join("\n");
}

module.exports = { medianSize, summarize, renderReport, renderItems };
