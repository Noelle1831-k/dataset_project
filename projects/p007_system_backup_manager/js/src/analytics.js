"use strict";

const MOD_CHECKSUM = 1000003;

function appliedRatio(vol) {
  if (vol.comp === 1) {
    return 35;
  }
  return 0;
}

function storedBytes(logical, ratio) {
  return Math.floor((logical * (100 - ratio)) / 100);
}

function savingsOf(logical, stored) {
  if (logical <= stored) {
    return 0;
  }
  return logical - stored;
}

function compressionGain(size, ratio) {
  const packed = storedBytes(size, ratio);
  return size - packed;
}

function restoreCost(snaps, sid) {
  if (sid < 1 || sid > snaps.length) {
    return null;
  }
  const index = sid - 1;
  let cost = snaps[index].logical;
  let cursor = index - 1;
  while (cursor >= 0) {
    const prev = snaps[cursor];
    if (prev.kind === "incr") {
      cost += prev.stored;
      cursor -= 1;
      continue;
    }
    break;
  }
  return cost;
}

function checksum(cost, logical) {
  return (cost * 31 + logical) % MOD_CHECKSUM;
}

function vaultTotals(vols) {
  let logical = 0;
  let stored = 0;
  for (let i = 0; i < vols.length; i += 1) {
    const sums = vols[i].totals();
    logical += sums.logical;
    stored += sums.stored;
  }
  return { logical, stored };
}

function volumeLine(vol, best) {
  const sums = vol.totals();
  let mark = "-";
  if (best !== null && vol.vid === best.vid) {
    mark = "*";
  }
  return (
    "  " +
    vol.vid +
    " name=" +
    vol.name +
    " comp=" +
    vol.comp +
    " snaps=" +
    vol.snaps.length +
    " logical=" +
    sums.logical +
    " saving=" +
    (sums.logical - sums.stored) +
    " " +
    mark
  );
}

module.exports = {
  MOD_CHECKSUM,
  appliedRatio,
  storedBytes,
  savingsOf,
  compressionGain,
  restoreCost,
  checksum,
  vaultTotals,
  volumeLine,
};
