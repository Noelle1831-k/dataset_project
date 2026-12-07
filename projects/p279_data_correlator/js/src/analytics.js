"use strict";

const parser = require("./parser");

const BPS = 10000;
const ERR = parser.ERR;

function moments(item) {
  const n = item.size();
  let sx = 0;
  let sy = 0;
  let sxx = 0;
  let syy = 0;
  let sxy = 0;
  for (let i = 0; i < n; i += 1) {
    const x = item.xs[i];
    const y = item.ys[i];
    sx += x;
    sy += y;
    sxx += x * x;
    syy += y * y;
    sxy += x * y;
  }
  return { n, sx, sy, sxx, syy, sxy };
}

function isqrtBig(value) {
  if (value <= 0n) {
    return 0n;
  }
  let root = value;
  let next = (root + 1n) / 2n;
  while (next < root) {
    root = next;
    next = (root + value / root) / 2n;
  }
  return root;
}

function pearsonBps(item) {
  const m = moments(item);
  if (m.n < 2) {
    return null;
  }
  const a = m.n * m.sxx - m.sx * m.sx;
  const b = m.n * m.syy - m.sy * m.sy;
  const d = m.n * m.sxy - m.sx * m.sy;
  if (a <= 0 || b <= 0) {
    return null;
  }
  const scale = isqrtBig(BigInt(a) * BigInt(b));
  if (scale === 0n) {
    return null;
  }
  const magBig = (BigInt(Math.abs(d)) * 10000n) / scale;
  let mag = Number(magBig);
  if (mag > BPS) {
    mag = BPS;
  }
  return d < 0 ? -mag : mag;
}

function doubledRanks(values) {
  const order = [];
  for (let i = 0; i < values.length; i += 1) {
    order.push(i);
  }
  order.sort(function cmp(left, right) {
    if (values[left] !== values[right]) {
      return values[left] - values[right];
    }
    return left - right;
  });
  const ranks = new Array(values.length).fill(0);
  let i = 0;
  while (i < order.length) {
    let j = i;
    while (j + 1 < order.length && values[order[j + 1]] === values[order[i]]) {
      j += 1;
    }
    const doubled = 2 * (i + 1) + (j - i);
    for (let k = i; k <= j; k += 1) {
      ranks[order[k]] = doubled;
    }
    i = j + 1;
  }
  return ranks;
}

function spearmanBps(item) {
  const n = item.size();
  if (n < 2) {
    return null;
  }
  const rx = doubledRanks(item.xs);
  const ry = doubledRanks(item.ys);
  let d2sum = 0;
  for (let i = 0; i < n; i += 1) {
    const diff = rx[i] - ry[i];
    d2sum += diff * diff;
  }
  const den = 2 * n * (n * n - 1);
  return BPS - Math.floor((3 * d2sum * BPS) / den);
}

function handleCorr(store, toks) {
  if (toks.length !== 2) {
    return ERR.SYNTAX;
  }
  const item = store.get(toks[1]);
  if (item === null) {
    return ERR.NO_DS;
  }
  if (item.size() < 2) {
    return ERR.SMALL;
  }
  const p = pearsonBps(item);
  if (p === null) {
    return ERR.DEGENERATE;
  }
  const s = spearmanBps(item);
  return "OK n=" + item.size() + " pearson=" + p + " spearman=" + s;
}

function truncMean(total, n) {
  if (n === 0) {
    return 0;
  }
  if (total >= 0) {
    return Math.floor(total / n);
  }
  return -Math.floor(-total / n);
}

function handleStats(store, toks) {
  if (toks.length !== 2) {
    return ERR.SYNTAX;
  }
  const item = store.get(toks[1]);
  if (item === null) {
    return ERR.NO_DS;
  }
  const m = moments(item);
  const mx = truncMean(m.sx, m.n);
  const my = truncMean(m.sy, m.n);
  let vx = 0;
  let vy = 0;
  if (m.n > 0) {
    vx = Math.floor(((m.n * m.sxx - m.sx * m.sx) * BPS) / (m.n * m.n));
    vy = Math.floor(((m.n * m.syy - m.sy * m.sy) * BPS) / (m.n * m.n));
  }
  return "OK n=" + m.n + " sx=" + m.sx + " sy=" + m.sy + " mx=" + mx +
    " my=" + my + " vx=" + vx + " vy=" + vy;
}

module.exports = {
  BPS,
  moments,
  isqrtBig,
  pearsonBps,
  doubledRanks,
  spearmanBps,
  handleCorr,
  truncMean,
  handleStats,
};
