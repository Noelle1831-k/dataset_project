"use strict";
// Domain entities, status codes and integer scoring rules.
const STATUS = {
  OK: "OK", BAD_ARG: "ERR SYNTAX", RANGE: "ERR RANGE", NOT_FOUND: "ERR NOENT",
  DUP: "ERR DUP", FULL: "ERR FULL", CHAIN: "ERR CHAIN", USED: "ERR USED",
  SELF: "ERR SELF", EMPTY: "ERR EMPTY", STATE: "ERR STATE",
};

function createTile(tid, num, x, y) {
  return { tid, num, x, y, path: 0 };
}

function createPath(head, first) {
  return { head, tiles: [first], gap: 0, score: 0 };
}

function pathLength(path) {
  return path.tiles.length;
}

function pathLast(path) {
  return path.tiles[path.tiles.length - 1];
}

function scoreOf(length, gap) {
  const steps = length - 1;
  if (steps <= 0) return 0;
  const raw = 1000 * steps + 40 * steps * steps - gap;
  return raw < 0 ? 0 : raw;
}

function chainOk(prevNum, nextNum) {
  return nextNum === prevNum + 1;
}

function extendPath(path, tile) {
  const prev = pathLast(path);
  path.gap += Math.abs(tile.x - prev.x) + Math.abs(tile.y - prev.y);
  path.tiles.push(tile);
  path.score = scoreOf(path.tiles.length, path.gap);
  return path.score;
}

function comparePaths(a, b) {
  if (a.score !== b.score) return b.score - a.score;
  if (a.head !== b.head) return a.head - b.head;
  return pathLength(b) - pathLength(a);
}

module.exports = { STATUS, createTile, createPath, pathLength, pathLast, scoreOf, chainOk, extendPath, comparePaths };
