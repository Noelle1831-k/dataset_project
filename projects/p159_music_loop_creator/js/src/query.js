"use strict";

function matches(track, instrument, minBars) {
  if (instrument !== "*" && track.instrument !== instrument) {
    return false;
  }
  if (track.bars < minBars) {
    return false;
  }
  return true;
}

function filterTracks(store, instrument, minBars) {
  const result = [];
  for (const track of store.allTracks()) {
    if (matches(track, instrument, minBars)) {
      result.push(track);
    }
  }
  return result;
}

function countActive(tracks) {
  let active = 0;
  for (const track of tracks) {
    if (track.active === 1) {
      active += 1;
    }
  }
  return active;
}

function totalBeats(tracks) {
  let total = 0;
  for (const track of tracks) {
    total += track.beats;
  }
  return total;
}

function lookup(store, ids) {
  const found = [];
  for (const trackId of ids) {
    const track = store.get(trackId);
    if (track !== undefined) {
      found.push(track);
    }
  }
  found.sort((a, b) => (a.id < b.id ? -1 : a.id > b.id ? 1 : 0));
  return found;
}

module.exports = { matches, filterTracks, countActive, totalBeats, lookup };
