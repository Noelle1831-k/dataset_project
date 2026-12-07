"use strict";

const { renderSegment } = require("./domain");
const { decodeEnum, decodeInt } = require("./lexer");

const SORT_FIELDS = ["ID", "QUALITY", "FLOW", "LENGTH", "TIME"];

function matches(seg, cls, minQuality, maxFlow) {
  if (cls !== null && seg.cls !== cls) {
    return false;
  }
  if (minQuality !== null && seg.quality < minQuality) {
    return false;
  }
  if (maxFlow !== null && seg.flow > maxFlow) {
    return false;
  }
  return true;
}

function sortKey(seg, field) {
  if (field === "QUALITY") {
    return [seg.quality, seg.sid];
  }
  if (field === "FLOW") {
    return [seg.flow, seg.sid];
  }
  if (field === "LENGTH") {
    return [seg.length, seg.sid];
  }
  if (field === "TIME") {
    return [seg.travelTime(), seg.sid];
  }
  return [seg.sid];
}

function compareKeys(left, right) {
  const span = Math.min(left.length, right.length);
  for (let i = 0; i < span; i += 1) {
    if (left[i] < right[i]) {
      return -1;
    }
    if (left[i] > right[i]) {
      return 1;
    }
  }
  return 0;
}

function applyFilter(repo, pairs) {
  const cls = decodeEnum(pairs, "class", ["HWY", "ART", "LOC"], null);
  const minQuality = decodeInt(pairs, "min_quality", 0, 100, null);
  const maxFlow = decodeInt(pairs, "max_flow", 0, 1000, null);
  const field = decodeEnum(pairs, "sort", SORT_FIELDS, "ID");
  const order = decodeEnum(pairs, "order", ["ASC", "DESC"], "ASC");
  const limit = decodeInt(pairs, "limit", 0, 100, 100);
  const rows = repo.ordered().filter((seg) => matches(seg, cls, minQuality, maxFlow));
  rows.sort((left, right) => compareKeys(sortKey(left, field), sortKey(right, field)));
  if (order === "DESC") {
    rows.reverse();
  }
  return { total: rows.length, rows: rows.slice(0, limit) };
}

function findRoute(repo, src, dst, pref) {
  if (src === dst) {
    return { cost: 0, hops: 0, path: [src] };
  }
  const adj = new Map();
  repo.ordered().forEach((seg) => {
    [seg.a, seg.b].forEach((node) => {
      if (!adj.has(node)) {
        adj.set(node, []);
      }
      adj.get(node).push(seg);
    });
  });
  if (!adj.has(src) || !adj.has(dst)) {
    return null;
  }
  const nodes = Array.from(adj.keys()).sort();
  const dist = new Map(nodes.map((node) => [node, null]));
  const hops = new Map(nodes.map((node) => [node, 0]));
  const prev = new Map();
  const settled = new Set();
  dist.set(src, 0);
  while (true) {
    let best = null;
    for (let i = 0; i < nodes.length; i += 1) {
      const node = nodes[i];
      if (settled.has(node) || dist.get(node) === null) {
        continue;
      }
      const cand = [dist.get(node), hops.get(node), node];
      if (best === null || compareKeys(cand, best) < 0) {
        best = cand;
      }
    }
    if (best === null) {
      break;
    }
    const cur = best[2];
    settled.add(cur);
    if (cur === dst) {
      break;
    }
    adj.get(cur).forEach((seg) => {
      const other = seg.a === cur ? seg.b : seg.a;
      if (settled.has(other)) {
        return;
      }
      const candDist = dist.get(cur) + seg.weight(pref);
      const candHops = hops.get(cur) + 1;
      const known = dist.get(other);
      if (known === null || candDist < known || (candDist === known && candHops < hops.get(other))) {
        dist.set(other, candDist);
        hops.set(other, candHops);
        prev.set(other, cur);
      }
    });
  }
  if (dist.get(dst) === null) {
    return null;
  }
  const path = [dst];
  while (path[path.length - 1] !== src) {
    path.push(prev.get(path[path.length - 1]));
  }
  path.reverse();
  return { cost: dist.get(dst), hops: hops.get(dst), path };
}

function renderRows(rows) {
  return rows.map((seg) => renderSegment(seg));
}

module.exports = { applyFilter, findRoute, renderRows, matches, sortKey };
