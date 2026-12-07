"use strict";

const {
  LexError, decodeEnum, decodeInt, decodeName, requireKeys, EASINGS
} = require("./lexer");

const MAX_TRACKS = 32;
const MAX_KEYS = 256;
const MAX_DURATION = 10000;
const MAX_VALUE = 10000;

function findKey(track, frame) {
  return track.keys.find((key) => key.frame === frame);
}

function sortKeys(track) {
  track.keys.sort((left, right) => left.frame - right.frame);
}

function createTrack(args) {
  requireKeys(args, ["track", "fps", "duration"], ["track", "fps", "duration"]);
  return {
    name: decodeName(args.track),
    fps: decodeInt(args.fps, 1, 120),
    duration: decodeInt(args.duration, 1, MAX_DURATION),
    keys: []
  };
}

function createKeyframe(args, track) {
  requireKeys(args, ["track", "frame", "value", "easing"],
    ["track", "frame", "value", "easing"]);
  const frame = decodeInt(args.frame, 0, track.duration);
  const value = decodeInt(args.value, 0, MAX_VALUE);
  const easing = decodeEnum(args.easing, EASINGS);
  if (track.keys.length >= MAX_KEYS) {
    throw new LexError("LIMIT");
  }
  if (findKey(track, frame) !== undefined) {
    throw new LexError("DUPLICATE");
  }
  return { frame, value, easing };
}

module.exports = {
  createTrack, createKeyframe, findKey, sortKeys,
  MAX_TRACKS, MAX_KEYS, MAX_DURATION, MAX_VALUE
};
