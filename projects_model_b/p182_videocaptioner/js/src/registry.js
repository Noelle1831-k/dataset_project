"use strict";

const {
  MAX_TRACKS,
  MAX_CUES_PER_TRACK,
  MAX_TOTAL_CUES,
  makeTrack,
  cueCount,
  sortedStarts,
} = require("./domain");
const { InputError } = require("./lexer");

function createRegistry() {
  const trackMap = Object.create(null);
  let sequence = 0;
  let totalCues = 0;

  function find(trackId) {
    if (!Object.hasOwn(trackMap, trackId)) {
      throw new InputError("NOTFOUND");
    }
    return trackMap[trackId];
  }

  function addTrack(trackId, lang, durationMs) {
    if (Object.hasOwn(trackMap, trackId)) {
      throw new InputError("DUP");
    }
    if (Object.keys(trackMap).length >= MAX_TRACKS) {
      throw new InputError("LIMIT");
    }
    sequence += 1;
    const track = makeTrack(trackId, lang, durationMs, sequence);
    trackMap[trackId] = track;
    return track;
  }

  function addCue(trackId, cue) {
    const track = find(trackId);
    if (Object.hasOwn(track.cues, String(cue.startMs))) {
      throw new InputError("DUP");
    }
    if (cueCount(track) >= MAX_CUES_PER_TRACK || totalCues >= MAX_TOTAL_CUES) {
      throw new InputError("LIMIT");
    }
    track.cues[cue.startMs] = cue;
    totalCues += 1;
    return track;
  }

  function putCue(track, cue) {
    track.cues[cue.startMs] = cue;
  }

  function removeCue(trackId, startMs) {
    const track = find(trackId);
    const key = String(startMs);
    if (!Object.hasOwn(track.cues, key)) {
      throw new InputError("NOTFOUND");
    }
    const cue = track.cues[key];
    delete track.cues[key];
    totalCues -= 1;
    return { track, cue };
  }

  function restoreCue(trackId, cue) {
    const track = find(trackId);
    track.cues[cue.startMs] = cue;
    totalCues += 1;
  }

  function removeTrack(trackId) {
    if (!Object.hasOwn(trackMap, trackId)) {
      throw new InputError("NOTFOUND");
    }
    const track = trackMap[trackId];
    totalCues -= cueCount(track);
    delete trackMap[trackId];
    return track;
  }

  function allTracks() {
    return Object.keys(trackMap).sort().map((trackId) => trackMap[trackId]);
  }

  function allCues() {
    const pairs = [];
    for (const track of allTracks()) {
      for (const start of sortedStarts(track)) {
        pairs.push([track, track.cues[start]]);
      }
    }
    return pairs;
  }

  return {
    find,
    addTrack,
    addCue,
    putCue,
    removeCue,
    restoreCue,
    removeTrack,
    allTracks,
    allCues,
    trackCount: () => Object.keys(trackMap).length,
    totalCueCount: () => totalCues,
  };
}

module.exports = { createRegistry };
