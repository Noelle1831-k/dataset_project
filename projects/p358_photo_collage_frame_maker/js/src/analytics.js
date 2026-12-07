"use strict";

const store = require("./store");

function accumulate(state) {
  let total = 0;
  let matte = 0;
  let top = 0;
  let low = 0;
  let first = true;
  for (const place of state.places.values()) {
    const area = store.areaOf(place);
    total += area;
    matte += store.matteOf(place, store.borderOf(state, place.fid));
    if (first) {
      top = area;
      low = area;
      first = false;
    } else if (area > top) {
      top = area;
    } else if (area < low) {
      low = area;
    }
  }
  return { total: total, matte: matte, top: top, low: low };
}

function cmdStats(state, args) {
  if (args.length !== 0) {
    return "ERR E_ARGS";
  }
  if (!state.hasCanvas()) {
    return "ERR E_NO_CANVAS";
  }
  const count = state.places.size;
  const agg = accumulate(state);
  const canvas = state.area();
  let free = canvas - agg.total;
  if (free < 0) {
    free = 0;
  }
  const mean = count > 0 ? Math.floor(agg.total / count) : 0;
  const fields = [
    count,
    state.images.size,
    state.frames.size,
    canvas,
    agg.total,
    free,
    mean,
    agg.top,
    agg.low,
    agg.matte,
  ];
  return "STATS " + fields.join(" ");
}

module.exports = { cmdStats, accumulate };
