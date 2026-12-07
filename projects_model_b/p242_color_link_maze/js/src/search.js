"use strict";

const { blockKey, colorName } = require("./domain");

function filterBlocks(registry, color) {
  const rows = registry.getBlocks().slice().sort((left, right) => {
    const a = blockKey(left);
    const b = blockKey(right);
    for (let i = 0; i < a.length; i += 1) {
      if (a[i] !== b[i]) return a[i] < b[i] ? -1 : 1;
    }
    return 0;
  });
  return rows.filter((block) => color === undefined || block.color === color)
    .map((block) => ({ id: block.id, color: colorName(block.color),
      row: block.row, col: block.col }));
}

function scanLinks(registry) {
  return registry.getLinks().slice()
    .sort((left, right) => (left.a - right.a) || (left.b - right.b))
    .map((link) => ({ a: link.a, b: link.b, color: colorName(link.color) }));
}

function leaderboard(registry, limit) {
  const counts = registry.colorCounts();
  const linkCounts = {};
  registry.getLinks().forEach((link) => {
    linkCounts[link.color] = (linkCounts[link.color] || 0) + 1;
  });
  const rows = Object.keys(counts).map(Number).map((code) => {
    const links = linkCounts[code] || 0;
    return { color: colorName(code), links: links, score: links * 10 + counts[code] * 5 };
  });
  rows.sort((left, right) => {
    if (left.links !== right.links) return right.links - left.links;
    if (left.score !== right.score) return right.score - left.score;
    return left.color < right.color ? -1 : left.color > right.color ? 1 : 0;
  });
  return rows.slice(0, limit);
}

module.exports = { filterBlocks, scanLinks, leaderboard };
