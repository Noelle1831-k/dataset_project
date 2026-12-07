"use strict";

const { MAX_COLOR } = require("./parser");
const ranking = require("./ranking");

function pending_count(store) {
  let total = 0;
  for (let color = 1; color <= MAX_COLOR; color += 1) {
    if (store.anchor_count(color) === 2 && !store.has_link(color)) {
      total += 1;
    }
  }
  return total;
}

function link_component(store) {
  let total = 0;
  for (let color = 1; color <= MAX_COLOR; color += 1) {
    const length = store.link_len(color);
    if (length > 0) {
      total += 100 + 10 * (length - 2);
    }
  }
  return total;
}

function compute_score(store) {
  const comp = link_component(store);
  const pending = pending_count(store);
  let total = comp - 15 * pending;
  const covered = store.covered();
  if (covered === store.rows * store.cols && pending === 0 && comp > 0) {
    total += 250;
  }
  return total;
}

function compute_stats(store) {
  let links = 0;
  let longest = 0;
  let sumlen = 0;
  for (let color = 1; color <= MAX_COLOR; color += 1) {
    const length = store.link_len(color);
    if (length > 0) {
      links += 1;
      sumlen += length;
      if (length > longest) {
        longest = length;
      }
    }
  }
  const covered = store.covered();
  const grid = store.rows * store.cols;
  const basis = Math.floor((covered * 10000) / grid);
  const meanlen = links > 0 ? Math.floor(sumlen / links) : 0;
  return {
    links: links,
    anchors: store.anchors.length,
    covered: covered,
    total: grid,
    coverage_bp: basis,
    longest: longest,
    meanlen: meanlen,
    pending: pending_count(store),
  };
}

function format_stats(store) {
  const stats = compute_stats(store);
  const top = ranking.format_top(store, 3);
  return (
    "STATS links=" + stats.links +
    " anchors=" + stats.anchors +
    " covered=" + stats.covered +
    " total=" + stats.total +
    " coverage_bp=" + stats.coverage_bp +
    " longest=" + stats.longest +
    " meanlen=" + stats.meanlen +
    " pending=" + stats.pending +
    " top=" + top
  );
}

module.exports = {
  pending_count,
  link_component,
  compute_score,
  compute_stats,
  format_stats,
};
