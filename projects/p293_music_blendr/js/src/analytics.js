"use strict";

const { scoreOf } = require("./ranking");

function totalDuration(tracks) {
  let total = 0;
  for (let i = 0; i < tracks.length; i += 1) {
    total += tracks[i].dur;
  }
  return total;
}

function meanBpm(tracks) {
  if (tracks.length === 0) {
    return 0;
  }
  let total = 0;
  for (let i = 0; i < tracks.length; i += 1) {
    total += tracks[i].bpm;
  }
  return Math.floor(total / tracks.length);
}

function medianBpm(tracks) {
  if (tracks.length === 0) {
    return 0;
  }
  const values = tracks.map((track) => track.bpm).sort((a, b) => a - b);
  const n = values.length;
  if (n % 2 === 1) {
    return values[Math.floor(n / 2)];
  }
  const left = values[n / 2 - 1];
  const right = values[n / 2];
  return Math.floor((left + right) / 2);
}

function loudest(tracks) {
  let best = null;
  for (let i = 0; i < tracks.length; i += 1) {
    const track = tracks[i];
    if (best === null) {
      best = track;
      continue;
    }
    if (track.gain > best.gain) {
      best = track;
    } else if (track.gain === best.gain && track.id < best.id) {
      best = track;
    }
  }
  return best;
}

function statsLine(store) {
  const ids = store.ids();
  const tracks = [];
  for (let i = 0; i < ids.length; i += 1) {
    const track = store.get(ids[i]);
    if (track !== null) {
      tracks.push(track);
    }
  }
  if (tracks.length === 0) {
    return "STATS count=0 dur=0 mean_bpm=0 median_bpm=0 max_gain=-:0";
  }
  const best = loudest(tracks);
  return "STATS count=" + tracks.length +
    " dur=" + totalDuration(tracks) +
    " mean_bpm=" + meanBpm(tracks) +
    " median_bpm=" + medianBpm(tracks) +
    " max_gain=" + best.id + ":" + best.gain;
}

function summary(store) {
  const ids = store.ids();
  const tracks = [];
  for (let i = 0; i < ids.length; i += 1) {
    const track = store.get(ids[i]);
    if (track !== null) {
      tracks.push(track);
    }
  }
  if (tracks.length === 0) {
    return [0, 0];
  }
  let total = 0;
  for (let i = 0; i < tracks.length; i += 1) {
    total += scoreOf(tracks[i]);
  }
  return [tracks.length, total];
}

module.exports = { totalDuration, meanBpm, medianBpm, loudest, statsLine, summary };
