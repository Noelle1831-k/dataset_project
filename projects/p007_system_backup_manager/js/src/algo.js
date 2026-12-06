"use strict";

const MOD_CHECKSUM = 1000003;

function storedBytes(logical, ratio) {
  return Math.floor((logical * (100 - ratio)) / 100);
}

function savingsOf(logical, stored) {
  if (logical <= stored) {
    return 0;
  }
  return logical - stored;
}

function restoreCost(snaps, sid) {
  if (sid < 1 || sid > snaps.length) {
    return null;
  }
  const idx = sid - 1;
  let cost = snaps[idx].logical;
  let cursor = idx - 1;
  while (cursor >= 0) {
    const prev = snaps[cursor];
    if (prev.kind !== "incr") {
      break;
    }
    cost += prev.stored;
    cursor -= 1;
  }
  return cost;
}

function checksum(cost, logical) {
  return (cost * 31 + logical) % MOD_CHECKSUM;
}

function rankBest(volumes) {
  let best = null;
  let bestVal = null;
  for (const v of volumes) {
    const val = v.savings();
    if (best === null) {
      best = v;
      bestVal = val;
      continue;
    }
    if (val > bestVal) {
      best = v;
      bestVal = val;
    } else if (val === bestVal && v.num < best.num) {
      best = v;
    }
  }
  return best;
}

function limitClamp(limit) {
  if (limit < 1) {
    return null;
  }
  if (limit > 50) {
    return 50;
  }
  return limit;
}

function compressionGain(size, ratio) {
  const packed = storedBytes(size, ratio);
  return size - packed;
}

module.exports = { MOD_CHECKSUM, storedBytes, savingsOf, restoreCost, checksum, rankBest, limitClamp, compressionGain };
