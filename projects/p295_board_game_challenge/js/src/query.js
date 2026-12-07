"use strict";

const { inBoard } = require("./parser");

const NEIGHBOURS = [[-1, 0], [1, 0], [0, -1], [0, 1]];
const INF = 1 << 30;

function normaliseBox(r1, c1, r2, c2) {
  let top = r1;
  let bottom = r2;
  let left = c1;
  let right = c2;
  if (top > bottom) {
    top = r2;
    bottom = r1;
  }
  if (left > right) {
    left = c2;
    right = c1;
  }
  return [top, left, bottom, right];
}

function rangeQuery(board, r1, c1, r2, c2) {
  const box = normaliseBox(r1, c1, r2, c2);
  const top = box[0];
  const left = box[1];
  const bottom = box[2];
  const right = box[3];
  if (!inBoard(board.rows, board.cols, top, left)) {
    return "ERR RANGE";
  }
  if (!inBoard(board.rows, board.cols, bottom, right)) {
    return "ERR RANGE";
  }
  let cells = 0;
  let total = 0;
  let minCost = 10;
  let maxCostValue = 0;
  let tokens = 0;
  let tokenSum = 0;
  let visited = 0;
  for (let r = top; r <= bottom; r += 1) {
    for (let c = left; c <= right; c += 1) {
      cells += 1;
      const cost = board.cost[r][c];
      total += cost;
      if (cost < minCost) {
        minCost = cost;
      }
      if (cost > maxCostValue) {
        maxCostValue = cost;
      }
      if (board.tok[r][c] !== 0) {
        tokens += 1;
        tokenSum += board.tok[r][c];
      }
      if (board.vis[r][c] !== 0) {
        visited += 1;
      }
    }
  }
  return "OK QUERY " + cells + " " + total + " " + minCost + " " +
    maxCostValue + " " + tokens + " " + tokenSum + " " + visited;
}

function shortestPath(board, tr, tc) {
  if (!inBoard(board.rows, board.cols, tr, tc)) {
    return "ERR RANGE";
  }
  const rows = board.rows;
  const cols = board.cols;
  const count = rows * cols;
  const dist = new Array(count).fill(INF);
  const hops = new Array(count).fill(INF);
  const settled = new Array(count).fill(0);
  const start = board.pr * cols + board.pc;
  dist[start] = 0;
  hops[start] = 0;
  while (true) {
    let best = -1;
    let bestDist = INF;
    let bestHops = INF;
    for (let idx = 0; idx < count; idx += 1) {
      if (settled[idx] !== 0) {
        continue;
      }
      if (dist[idx] < bestDist) {
        best = idx;
        bestDist = dist[idx];
        bestHops = hops[idx];
      } else if (dist[idx] === bestDist && hops[idx] < bestHops) {
        best = idx;
        bestHops = hops[idx];
      }
    }
    if (best < 0 || bestDist >= INF) {
      break;
    }
    settled[best] = 1;
    const br = Math.floor(best / cols);
    const bc = best % cols;
    for (let k = 0; k < NEIGHBOURS.length; k += 1) {
      const nr = br + NEIGHBOURS[k][0];
      const nc = bc + NEIGHBOURS[k][1];
      if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) {
        continue;
      }
      const nidx = nr * cols + nc;
      if (settled[nidx] !== 0) {
        continue;
      }
      const candidate = bestDist + board.cost[nr][nc];
      const chop = bestHops + 1;
      if (candidate < dist[nidx] ||
          (candidate === dist[nidx] && chop < hops[nidx])) {
        dist[nidx] = candidate;
        hops[nidx] = chop;
      }
    }
  }
  const target = tr * cols + tc;
  if (dist[target] >= INF) {
    return "ERR UNREACHABLE";
  }
  const feasible = dist[target] <= board.energy ? 1 : 0;
  return "OK PATH " + dist[target] + " " + hops[target] + " " + feasible;
}

module.exports = { normaliseBox, rangeQuery, shortestPath, NEIGHBOURS };
