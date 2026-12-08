"use strict";

const BPM_MIN = 40;
const BPM_MAX = 300;
const GAIN_MIN = 0;
const GAIN_MAX = 2000;
const FADE_MAX = 1000;
const METRICS = ["bpm", "gain", "beats", "energy"];

function clamp(value, low, high) {
  if (value < low) return low;
  if (value > high) return high;
  return value;
}

function energy(track) {
  return Math.floor((track.bpm * track.gain * track.beats) / 1000);
}

function makeTrack(id, bpm, gain, beats) {
  return { id, bpm, gain, beats };
}

function blendTrack(out, left, right, fade, shift) {
  const leftWeight = FADE_MAX - fade;
  const bpm = Math.floor((left.bpm * leftWeight + right.bpm * fade) / FADE_MAX);
  const rawGain = Math.floor((left.gain * leftWeight + right.gain * fade) / FADE_MAX);
  const gain = clamp(rawGain + shift * 25, GAIN_MIN, GAIN_MAX);
  const beats = Math.floor((left.beats + right.beats) / 2);
  return { id: out, bpm: clamp(bpm, BPM_MIN, BPM_MAX), gain, beats: clamp(beats, 1, 512) };
}

module.exports = { BPM_MIN, BPM_MAX, GAIN_MIN, GAIN_MAX, FADE_MAX, METRICS,
  clamp, energy, makeTrack, blendTrack };
