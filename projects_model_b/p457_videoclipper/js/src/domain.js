"use strict";

const MAX_POSITION_MS = 86400000;
const MAX_CLIP_MS = 3600000;
const MAX_PRIORITY = 9;
const MAX_SCORE_BP = 10000;
const LONG_CLIP_MS = 300000;

const ERR_ARG = "ARG";
const ERR_RANGE = "RANGE";

function clipLength(clip) {
  return clip.endMs - clip.startMs;
}

function isLong(clip) {
  return clipLength(clip) > LONG_CLIP_MS;
}

function cloneClip(clip) {
  return {
    id: clip.id,
    source: clip.source,
    startMs: clip.startMs,
    endMs: clip.endMs,
    priority: clip.priority,
    scoreBp: clip.scoreBp,
  };
}

function validateFields(startMs, endMs, priority, scoreBp) {
  if (startMs < 0 || endMs > MAX_POSITION_MS) return ERR_RANGE;
  if (endMs <= startMs || endMs - startMs > MAX_CLIP_MS) return ERR_RANGE;
  if (priority < 0 || priority > MAX_PRIORITY) return ERR_ARG;
  if (scoreBp < 0 || scoreBp > MAX_SCORE_BP) return ERR_ARG;
  return undefined;
}

function buildClip(id, source, startMs, endMs, priority, scoreBp) {
  const error = validateFields(startMs, endMs, priority, scoreBp);
  if (error !== undefined) return { clip: undefined, error };
  return {
    clip: { id, source, startMs, endMs, priority, scoreBp },
    error: undefined,
  };
}

module.exports = {
  LONG_CLIP_MS,
  ERR_ARG,
  ERR_RANGE,
  clipLength,
  isLong,
  cloneClip,
  validateFields,
  buildClip,
};
