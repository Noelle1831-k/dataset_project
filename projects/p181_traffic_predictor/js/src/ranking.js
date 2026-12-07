"use strict";

const parser = require("./parser");
const store = require("./store");
const analytics = require("./analytics");
const query = require("./query");

const KERNEL_RADIUS = 3;

function clamp(value, low, high) {
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

function exposure(lengthM) {
  const value = Math.floor(lengthM / 500) * 60;
  if (value > 600) {
    return 600;
  }
  return value;
}

function peakShift(hour) {
  if (hour >= 7 && hour <= 9) {
    return 900;
  }
  if (hour >= 17 && hour <= 19) {
    return 1100;
  }
  if (hour <= 4) {
    return -700;
  }
  return 0;
}

function kernelWeight(hour, other) {
  let delta = hour - other;
  if (delta < 0) {
    delta = -delta;
  }
  if (delta > 12) {
    delta = 24 - delta;
  }
  if (delta > KERNEL_RADIUS) {
    return 0;
  }
  return 4 - delta;
}

function obsRisk(seg, slot) {
  const free = parser.FREE_SPEED[seg.cls];
  const vehicles = slot[0];
  const speed = slot[1];
  const occ = slot[2];
  let deficit = 0;
  if (speed < free) {
    deficit = Math.floor((free - speed) * 10000 / free);
  }
  deficit = clamp(deficit, 0, 10000);
  const capacity = seg.lanes * 1200;
  const density = clamp(Math.floor(vehicles * 10000 / capacity), 0, 10000);
  const value = Math.floor((occ * 6 + deficit * 3 + density) / 10);
  return clamp(value, 0, 10000);
}

function forecast(seg, hour) {
  let numerator = 0;
  let denominator = 0;
  let other = 0;
  while (other < 24) {
    const slot = store.slotOf(seg, other);
    if (slot !== null) {
      const weight = kernelWeight(hour, other);
      if (weight > 0) {
        numerator += weight * obsRisk(seg, slot);
        denominator += weight;
      }
    }
    other += 1;
  }
  let base = 0;
  if (denominator > 0) {
    base = Math.floor(numerator / denominator);
  } else {
    base = parser.BASE_RISK[seg.cls];
  }
  const total = base + exposure(seg.lengthM) + peakShift(hour);
  return clamp(total, 0, 10000);
}

function peakRisk(seg) {
  let best = -1;
  let bestHour = 0;
  let hour = 0;
  while (hour < 24) {
    const value = forecast(seg, hour);
    if (value > best) {
      best = value;
      bestHour = hour;
    }
    hour += 1;
  }
  return [best, bestHour];
}

function comesFirst(left, right) {
  if (left[0] !== right[0]) {
    return left[0] > right[0];
  }
  return left[1] < right[1];
}

function orderRows(rows) {
  const arr = rows.slice();
  let i = 1;
  while (i < arr.length) {
    const cur = arr[i];
    let j = i - 1;
    while (j >= 0 && comesFirst(cur, arr[j])) {
      arr[j + 1] = arr[j];
      j -= 1;
    }
    arr[j + 1] = cur;
    i += 1;
  }
  return arr;
}

function cmdPredict(st, tokens) {
  const hit = query.find(st, tokens[1]);
  if (hit.err !== null) {
    return hit.err;
  }
  const hour = parser.parseBounded(tokens[2], 0, 23);
  if (hour.err !== null) {
    return hour.err;
  }
  const value = forecast(hit.seg, hour.value);
  return "PRED " + hit.seg.sid + " " + hour.value + " " + value + " " + analytics.levelFor(value);
}

function cmdRank(st, tokens) {
  const k = parser.parseBounded(tokens[1], 1, 256);
  if (k.err !== null) {
    return k.err;
  }
  const rows = [];
  const segs = store.allSegments(st);
  for (let i = 0; i < segs.length; i += 1) {
    const peak = peakRisk(segs[i]);
    rows.push([peak[0], segs[i].sid, peak[1]]);
  }
  const ordered = orderRows(rows);
  const lines = [];
  for (let index = 0; index < ordered.length; index += 1) {
    if (index >= k.value) {
      break;
    }
    const row = ordered[index];
    lines.push("RANK " + (index + 1) + " " + row[1] + " " + row[2] + " " + row[0]);
  }
  lines.push("TOTAL " + lines.length);
  return lines.join("\n");
}

module.exports = { clamp, exposure, peakShift, kernelWeight, obsRisk, forecast, peakRisk, comesFirst, orderRows, cmdPredict, cmdRank };
