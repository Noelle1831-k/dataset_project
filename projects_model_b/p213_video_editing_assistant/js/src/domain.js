"use strict";

const ACTIONS = ["TRIM", "COLOR_BOOST", "STABILIZE", "REFRAME", "KEEP", "BALANCE"];
const SORTS = ["score", "id", "duration"];
const METRICS = ["score", "quality", "duration"];
const MAX_JOURNAL = 64;

function scoreFor(quality, motion, tilt) {
  return quality * 60 + (100 - Math.abs(motion - 45)) * 25
    + (100 - Math.abs(tilt - 50)) * 15;
}

function actionFor(duration, quality, motion, tilt, score) {
  if (duration > 180000) return "TRIM";
  if (quality < 45) return "COLOR_BOOST";
  if (motion >= 78) return "STABILIZE";
  if (tilt >= 68) return "REFRAME";
  if (score >= 7200) return "KEEP";
  return "BALANCE";
}

function createClip(cid, duration, quality, motion, tilt) {
  if (duration < 1000 || duration > 600000 || quality < 0 || quality > 100) {
    throw new Error("RANGE");
  }
  if (motion < 0 || motion > 100 || tilt < 0 || tilt > 100) throw new Error("RANGE");
  const score = scoreFor(quality, motion, tilt);
  return { id: cid, dur: duration, quality, motion, tilt, score,
    action: actionFor(duration, quality, motion, tilt, score) };
}

function updateClip(clip, quality, motion, tilt) {
  const nextQuality = quality === undefined ? clip.quality : quality;
  const nextMotion = motion === undefined ? clip.motion : motion;
  const nextTilt = tilt === undefined ? clip.tilt : tilt;
  if (nextQuality < 0 || nextQuality > 100 || nextMotion < 0 || nextMotion > 100) {
    throw new Error("RANGE");
  }
  if (nextTilt < 0 || nextTilt > 100) throw new Error("RANGE");
  const score = scoreFor(nextQuality, nextMotion, nextTilt);
  return { ...clip, quality: nextQuality, motion: nextMotion, tilt: nextTilt, score,
    action: actionFor(clip.dur, nextQuality, nextMotion, nextTilt, score) };
}

module.exports = { ACTIONS, SORTS, METRICS, MAX_JOURNAL, scoreFor, actionFor,
  createClip, updateClip };
