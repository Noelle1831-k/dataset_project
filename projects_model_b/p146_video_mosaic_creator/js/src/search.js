"use strict";

const domain = require("./domain");

function matches(clip, minMotion, tag) {
  if (clip.motion < minMotion) {
    return false;
  }
  if (tag !== domain.TAG_ANY && clip.tag !== tag) {
    return false;
  }
  return true;
}

function compareClips(left, right) {
  if (left.motion !== right.motion) {
    return right.motion - left.motion;
  }
  if (left.durationMs !== right.durationMs) {
    return right.durationMs - left.durationMs;
  }
  if (left.clipId < right.clipId) {
    return -1;
  }
  if (left.clipId > right.clipId) {
    return 1;
  }
  return 0;
}

function filterClips(clips, minMotion, tag) {
  const found = Object.values(clips).filter((clip) => matches(clip, minMotion, tag));
  found.sort(compareClips);
  return found;
}

function cellEffects(registry, speedBp) {
  const cells = registry.getCells();
  const keys = Object.keys(cells).sort((left, right) => Number(left) - Number(right));
  const effects = [];
  for (let i = 0; i < keys.length; i += 1) {
    const index = Number(keys[i]);
    const clip = registry.getClip(cells[keys[i]]);
    if (clip === null) {
      continue;
    }
    effects.push({
      cell: index,
      clip,
      eff: domain.effectiveMs(clip.durationMs, speedBp),
    });
  }
  return effects;
}

function compareRows(left, right) {
  if (left.clip.motion !== right.clip.motion) {
    return right.clip.motion - left.clip.motion;
  }
  if (left.eff !== right.eff) {
    return right.eff - left.eff;
  }
  if (left.clip.clipId < right.clip.clipId) {
    return -1;
  }
  if (left.clip.clipId > right.clip.clipId) {
    return 1;
  }
  return 0;
}

function topRows(effects, limit) {
  const ordered = effects.slice().sort(compareRows);
  const count = limit > ordered.length ? ordered.length : limit;
  return ordered.slice(0, count);
}

module.exports = { matches, compareClips, filterClips, cellEffects, topRows };
