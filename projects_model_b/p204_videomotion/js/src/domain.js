"use strict";

const MAX_FRAMES = 100000;
const MAX_DURATION_MS = 86400000;
const MAX_BPS = 10000;
const MAX_LEADERBOARD_K = 50;

const ST_OK = 0;
const ST_BAD_ARG = 1;
const ST_NOT_FOUND = 2;
const ST_EMPTY = 3;

function registrationOk(frames, durationMs) {
  return frames >= 1 && frames <= MAX_FRAMES && durationMs >= 0 && durationMs <= MAX_DURATION_MS;
}

function createClip(clipId, frames, durationMs) {
  if (!registrationOk(frames, durationMs)) {
    throw new Error("clip spec");
  }
  return {
    clipId,
    frames,
    durationMs,
    marks: new Map(),
    markCount: 0,
    motionSum: 0,
  };
}

function applyMark(clip, frame, bps) {
  const prev = clip.marks.has(frame) ? clip.marks.get(frame) : null;
  if (prev === null) {
    clip.markCount += 1;
  } else {
    clip.motionSum -= prev;
  }
  clip.marks.set(frame, bps);
  clip.motionSum += bps;
  return prev;
}

function clearMark(clip, frame) {
  const prev = clip.marks.has(frame) ? clip.marks.get(frame) : null;
  if (prev !== null) {
    clip.marks.delete(frame);
    clip.markCount -= 1;
    clip.motionSum -= prev;
  }
  return prev;
}

function frameInClip(clip, frame) {
  return frame >= 0 && frame < clip.frames;
}

function motionInBounds(bps) {
  return bps >= 0 && bps <= MAX_BPS;
}

function labelFor(status) {
  if (status === ST_OK) return "OK";
  if (status === ST_BAD_ARG) return "BAD_ARG";
  if (status === ST_NOT_FOUND) return "NOT_FOUND";
  if (status === ST_EMPTY) return "EMPTY";
  return "UNKNOWN";
}

module.exports = {
  MAX_FRAMES,
  MAX_DURATION_MS,
  MAX_BPS,
  MAX_LEADERBOARD_K,
  ST_OK,
  ST_BAD_ARG,
  ST_NOT_FOUND,
  ST_EMPTY,
  registrationOk,
  createClip,
  applyMark,
  clearMark,
  frameInClip,
  motionInBounds,
  labelFor,
};
