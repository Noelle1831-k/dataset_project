"use strict";

const STYLE_PATTERNS = Object.freeze({
  CLASSIC: [3, 7, 12, 16, 19],
  JAZZ: [4, 7, 11, 14, 18],
  FOLK: [2, 5, 9, 12, 16],
  CINEMA: [5, 8, 12, 17, 21],
});
const STYLE_NAMES = Object.keys(STYLE_PATTERNS);
const MAX_NOTES = 16;
const MAX_HARMONY = 80;

function normalizeStyle(token) {
  const style = token.toUpperCase();
  return STYLE_PATTERNS[style] === undefined ? null : style;
}

function buildTrack(id, key, style, level, notes) {
  const track = {
    id,
    key,
    style,
    level,
    notes: notes.slice(),
    harmony: [],
    totalInterval: 0,
    span: 0,
    tension: 0,
    score: 0,
  };
  recomputeHarmony(track);
  return track;
}

function recomputeHarmony(track) {
  const pattern = STYLE_PATTERNS[track.style];
  const voices = 2 + Math.floor(track.level / 30);
  const harmony = [];
  let total = 0;
  let tension = 0;
  for (let index = 0; index < track.notes.length; index += 1) {
    const base = track.notes[index];
    for (let voice = 0; voice < voices; voice += 1) {
      const raw = base + pattern[voice] + ((track.key + 2 * index + track.level) % 3) - 1;
      if (raw < 0 || raw > 127) {
        tension += 1;
      }
      let note = raw;
      if (note < 0) note = 0;
      if (note > 127) note = 127;
      harmony.push(note);
      total += raw - base;
    }
  }
  let low = harmony[0] === undefined ? 0 : harmony[0];
  let high = low;
  for (const note of harmony) {
    low = Math.min(low, note);
    high = Math.max(high, note);
  }
  track.harmony = harmony;
  track.totalInterval = total;
  track.tension = tension;
  track.span = harmony.length === 0 ? 0 : high - low;
  track.score = Math.floor((total * 5 + harmony.length * 11 + track.level * 7 + track.notes.length * 13) / 10);
  return track;
}

function cloneTrack(track) {
  return {
    ...track,
    notes: track.notes.slice(),
    harmony: track.harmony.slice(),
  };
}

function applyEdits(track, key, style, level, notes) {
  return buildTrack(track.id, key, style, level, notes);
}

module.exports = {
  STYLE_PATTERNS,
  STYLE_NAMES,
  MAX_NOTES,
  MAX_HARMONY,
  normalizeStyle,
  buildTrack,
  recomputeHarmony,
  cloneTrack,
  applyEdits,
};
