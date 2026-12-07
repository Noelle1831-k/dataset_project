"use strict";

const store = require("./store");

const BYTES_PER_MB = 1000000;

function footprint_total(state) {
  let total = 0;
  state.cams.forEach((cam) => {
    total += cam.footprint();
  });
  return total;
}

function lower_median(values) {
  const arr = values.slice();
  let i = 1;
  while (i < arr.length) {
    const key = arr[i];
    let j = i - 1;
    while (j >= 0 && arr[j] > key) {
      arr[j + 1] = arr[j];
      j -= 1;
    }
    arr[j + 1] = key;
    i += 1;
  }
  if (arr.length === 0) {
    return 0;
  }
  return arr[Math.floor((arr.length - 1) / 2)];
}

function do_stats(state, tokens) {
  if (tokens.length !== 1) {
    return ["ERR ARG_COUNT"];
  }
  let online = 0;
  let alert_cams = 0;
  let warn_cams = 0;
  state.cams.forEach((cam) => {
    if (cam.active === 1) {
      online += 1;
    }
    const label = store.cam_state(cam);
    if (label === store.STATE_ALERT) {
      alert_cams += 1;
    } else if (label === store.STATE_WARN) {
      warn_cams += 1;
    }
  });
  const event_count = state.events.length;
  let severity_sum = 0;
  for (let i = 0; i < state.events.length; i += 1) {
    severity_sum += state.events[i];
  }
  let mean = 0;
  if (event_count > 0) {
    mean = Math.floor(severity_sum / event_count);
  }
  const total_bytes = footprint_total(state);
  const megabytes = Math.floor(total_bytes / BYTES_PER_MB);
  const median = lower_median(state.events);
  const line = "STATS cams=" + state.cams.size
    + " online=" + online
    + " alerts=" + alert_cams
    + " warns=" + warn_cams
    + " events=" + event_count
    + " severity=" + severity_sum
    + " bytes=" + total_bytes
    + " mb=" + megabytes
    + " mean=" + mean
    + " median=" + median;
  return [line];
}

module.exports = {
  footprint_total,
  lower_median,
  do_stats,
};
