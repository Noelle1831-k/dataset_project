"use strict";

const parser = require("./parser");

const KINDS = ["SHAPE", "IMAGE", "ICON", "NOTE"];

function totals(canvas) {
  let count = 0;
  let areaTotal = 0;
  let areaMax = 0;
  const ids = Array.from(canvas.elements.keys());
  for (let i = 0; i < ids.length; i += 1) {
    const elem = canvas.elements.get(ids[i]);
    const area = parser.areaOf(elem);
    count += 1;
    areaTotal += area;
    if (area > areaMax) {
      areaMax = area;
    }
  }
  return { count, areaTotal, areaMax, links: canvas.linkCount };
}

function floorMean(total, count) {
  if (count <= 0) {
    return 0;
  }
  return Math.floor(total / count);
}

function kindCounts(canvas) {
  const buckets = {};
  for (let i = 0; i < KINDS.length; i += 1) {
    buckets[KINDS[i]] = 0;
  }
  const ids = Array.from(canvas.elements.keys());
  for (let i = 0; i < ids.length; i += 1) {
    const kind = canvas.elements.get(ids[i]).kind;
    if (kind in buckets) {
      buckets[kind] += 1;
    } else {
      buckets[kind] = 1;
    }
  }
  return buckets;
}

function statsLines(canvas) {
  const summary = totals(canvas);
  const mean = floorMean(summary.areaTotal, summary.count);
  const buckets = kindCounts(canvas);
  const lines = ["OK STATS"];
  lines.push("count " + summary.count);
  lines.push("area_total " + summary.areaTotal);
  lines.push("area_mean " + mean);
  lines.push("area_max " + summary.areaMax);
  lines.push("links " + summary.links);
  lines.push("kinds " + buckets.SHAPE + " " + buckets.IMAGE + " " + buckets.ICON + " " + buckets.NOTE);
  return lines;
}

function exportLines(canvas) {
  if (!canvas.ready()) {
    return ["ERR NO_CANVAS"];
  }
  const ids = Array.from(canvas.elements.keys());
  ids.sort(function (left, right) {
    const le = canvas.elements.get(left);
    const re = canvas.elements.get(right);
    if (le.layer !== re.layer) {
      return le.layer - re.layer;
    }
    return left < right ? -1 : left > right ? 1 : 0;
  });
  const header = "OK EXPORT " + canvas.width + " " + canvas.height + " " +
    ids.length + " " + canvas.linkCount;
  const lines = [header];
  let index = 0;
  while (index < ids.length) {
    const elem = canvas.elements.get(ids[index]);
    lines.push(elem.layer + " " + elem.id + " " + elem.kind + " " + elem.x + " " +
      elem.y + " " + elem.w + " " + elem.h + " " + elem.style);
    index += 1;
  }
  return lines;
}

module.exports = { KINDS, totals, floorMean, kindCounts, statsLines, exportLines };
