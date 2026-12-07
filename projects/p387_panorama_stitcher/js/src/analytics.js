"use strict";

const MODULUS = 1000003;

function checksumOf(store) {
  let total = 0;
  for (const frame of store.frames) {
    total += frame.x * 3 + frame.y * 5 + frame.w * 7 + frame.h * 11;
    total += frame.lum * 13;
  }
  let remainder = total % MODULUS;
  if (remainder < 0) {
    remainder += MODULUS;
  }
  return remainder;
}

function computeStats(store) {
  const count = store.count();
  if (count === 0) {
    return [0, 0, 0, 0, 0, 0, 0, 0];
  }
  let totalArea = 0;
  let totalLum = 0;
  const lums = [];
  for (const frame of store.frames) {
    totalArea += frame.w * frame.h;
    totalLum += frame.lum;
    lums.push(frame.lum);
  }
  lums.sort((left, right) => left - right);
  const mean = Math.floor(totalLum / count);
  let median = 0;
  if (count % 2 === 1) {
    median = lums[Math.floor(count / 2)];
  } else {
    median = Math.floor((lums[count / 2 - 1] + lums[count / 2]) / 2);
  }
  const span = store.spanWidth();
  return [count, totalArea, mean, median, lums[0], lums[lums.length - 1],
    span, checksumOf(store)];
}

function idsLine(prefix, ids) {
  if (ids.length === 0) {
    return prefix + " 0";
  }
  return prefix + " " + ids.length + " " + ids.join(" ");
}

function statsLine(stats) {
  const parts = ["OK STATS"];
  for (const value of stats) {
    parts.push(String(value));
  }
  return parts.join(" ");
}

module.exports = { MODULUS, checksumOf, computeStats, idsLine, statsLine };
