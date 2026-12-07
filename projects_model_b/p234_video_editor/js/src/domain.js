"use strict";

const KINDS = ["video", "audio", "image", "text"];
const TRACKS = ["v1", "v2", "a1", "a2"];
const EFFECTS = ["none", "blur", "sepia", "sharpen"];
const MAX_ASSETS = 128;
const MAX_CLIPS = 512;
const MAX_HISTORY = 512;
const MAX_TIME = 3600000;

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function defaultTrack(kind) {
  return kind === "audio" ? "a1" : "v1";
}

function trackForKind(kind, track) {
  if (!TRACKS.includes(track)) {
    return false;
  }
  return kind === "audio" ? (track === "a1" || track === "a2")
    : (track === "v1" || track === "v2");
}

function checkAsset(kind, duration) {
  if (!KINDS.includes(kind)) {
    throw new DomainError("SYNTAX");
  }
  if (!Number.isInteger(duration) || duration < 1 || duration > MAX_TIME) {
    throw new DomainError("RANGE");
  }
}

function checkTrim(asset, inMs, outMs, start) {
  if (!Number.isInteger(start) || start < 0 || start > MAX_TIME) {
    throw new DomainError("RANGE");
  }
  if (inMs < 0 || outMs <= inMs || outMs > asset.duration) {
    throw new DomainError("RANGE");
  }
}

function checkEffect(effect, strength) {
  if (!EFFECTS.includes(effect)) {
    throw new DomainError("SYNTAX");
  }
  if (!Number.isInteger(strength) || strength < 0 || strength > 100) {
    throw new DomainError("RANGE");
  }
  if (effect === "none" && strength !== 0) {
    throw new DomainError("STATE");
  }
  if (effect !== "none" && strength === 0) {
    throw new DomainError("RANGE");
  }
}

function checkGain(gain) {
  if (!Number.isInteger(gain) || gain < -1000 || gain > 1000) {
    throw new DomainError("RANGE");
  }
}

function createAsset(ident, kind, duration) {
  checkAsset(kind, duration);
  return { ident, kind, duration };
}

function createClip(ident, asset, track, start, inMs, outMs, effect, strength, gain) {
  checkTrim(asset, inMs, outMs, start);
  if (!trackForKind(asset.kind, track)) {
    throw new DomainError("STATE");
  }
  checkEffect(effect, strength);
  checkGain(gain);
  return {
    ident, asset: asset.ident, track, start, inMs, outMs,
    effect, strength, gain, duration: outMs - inMs,
  };
}

module.exports = {
  KINDS, TRACKS, EFFECTS, MAX_ASSETS, MAX_CLIPS, MAX_HISTORY, MAX_TIME,
  DomainError, defaultTrack, trackForKind, checkAsset, checkTrim,
  checkEffect, checkGain, createAsset, createClip,
};
