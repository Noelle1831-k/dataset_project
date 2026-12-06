"use strict";

function trackMotion(track) {
  let total = 0;
  let i = 0;
  while (i + 1 < track.frames.length) {
    const first = track.frames[i];
    const second = track.frames[i + 1];
    let dx = second[1] - first[1];
    let dy = second[2] - first[2];
    if (dx < 0) {
      dx = -dx;
    }
    if (dy < 0) {
      dy = -dy;
    }
    total += dx + dy;
    i += 1;
  }
  return total;
}

function medianValue(values) {
  const count = values.length;
  if (count === 0) {
    return 0;
  }
  if (count % 2 === 1) {
    return values[Math.floor(count / 2)];
  }
  return Math.floor((values[count / 2 - 1] + values[count / 2]) / 2);
}

function cmdStats(store, args) {
  if (args.length !== 0) {
    return "ERR ARG";
  }
  const tracks = store.tracks;
  let keys = 0;
  let motion = 0;
  let lowFrame = -1;
  let highFrame = -1;
  const motions = [];
  for (const track of tracks) {
    keys += track.keyCount();
    const value = trackMotion(track);
    motion += value;
    motions.push(value);
    if (track.frames.length > 0) {
      const firstFrame = track.frames[0][0];
      const lastFrame = track.frames[track.frames.length - 1][0];
      if (lowFrame < 0 || firstFrame < lowFrame) {
        lowFrame = firstFrame;
      }
      if (highFrame < 0 || lastFrame > highFrame) {
        highFrame = lastFrame;
      }
    }
  }
  const mean = tracks.length === 0 ? 0 : Math.floor(keys / tracks.length);
  const span = lowFrame < 0 ? 0 : highFrame - lowFrame;
  motions.sort((a, b) => a - b);
  return "STATS tracks=" + tracks.length + " keys=" + keys + " motion=" + motion +
    " mean=" + mean + " median=" + medianValue(motions) + " span=" + span;
}

module.exports = { trackMotion, medianValue, cmdStats };
