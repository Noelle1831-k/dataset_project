"use strict";
// Caption entities and pure helper functions.

const STATUS = Object.freeze({
  Ok: 0,
  BadArg: 1,
  NotFound: 2,
  Empty: 3,
});

function makeCue(startMs, durMs, text) {
  return { startMs, durMs, text };
}

function cueEnd(cue) {
  return cue.startMs + cue.durMs;
}

function makeVideo(vid, durMs, lang) {
  return { vid, durMs, lang, cues: [] };
}

function coverageBp(video) {
  let covered = 0;
  for (const cue of video.cues) covered += cue.durMs;
  return Math.floor((covered * 10000) / video.durMs);
}

function charCount(video) {
  let total = 0;
  for (const cue of video.cues) total += cue.text.length;
  return total;
}

function gapCount(video) {
  if (video.cues.length === 0) return 0;
  let count = 0;
  let cursor = 0;
  for (const cue of video.cues) {
    if (cue.startMs > cursor) count += 1;
    cursor = cueEnd(cue);
  }
  if (cursor < video.durMs) count += 1;
  return count;
}

function cueAt(video, startMs) {
  for (const cue of video.cues) {
    if (cue.startMs === startMs) return cue;
  }
  return undefined;
}

function fits(video, cue) {
  return cue.startMs >= 0 && cue.durMs > 0 && cueEnd(cue) <= video.durMs;
}

function installCue(video, cue) {
  for (const other of video.cues) {
    if (cue.startMs === other.startMs) return "EXISTS";
    if (cue.startMs < cueEnd(other) && other.startMs < cueEnd(cue)) return "OVERLAP";
  }
  video.cues.push(cue);
  video.cues.sort((left, right) => left.startMs - right.startMs);
  return null;
}

function removeCue(video, startMs) {
  for (let index = 0; index < video.cues.length; index += 1) {
    if (video.cues[index].startMs === startMs) {
      return video.cues.splice(index, 1)[0];
    }
  }
  return undefined;
}

module.exports = {
  STATUS, makeCue, cueEnd, makeVideo, coverageBp, charCount,
  gapCount, cueAt, fits, installCue, removeCue,
};
