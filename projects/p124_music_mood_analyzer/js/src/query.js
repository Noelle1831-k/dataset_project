"use strict";

const { MOODS } = require("./store");

function filterByMood(tracks, mood) {
  const kept = [];
  for (const track of tracks) {
    if (track.mood === mood) {
      kept.push(track);
    }
  }
  return kept;
}

function scanScore(tracks, low, high) {
  const found = [];
  for (const track of tracks) {
    if (track.score < low) {
      continue;
    }
    if (track.score > high) {
      break;
    }
    found.push(track);
  }
  return found;
}

function resolveMood(text) {
  const candidate = text.toLowerCase();
  for (const mood of MOODS) {
    if (mood === candidate) {
      return mood;
    }
  }
  return null;
}

function formatShow(track) {
  const parts = ["OK", "SHOW", track.trackId];
  for (const value of track.features()) {
    parts.push(String(value));
  }
  parts.push(track.mood);
  parts.push(String(track.score));
  return parts.join(" ");
}

function formatList(store, mood, limit) {
  let tracks = store.allTracks();
  if (mood !== null) {
    tracks = filterByMood(tracks, mood);
  }
  const rows = [];
  let emitted = 0;
  for (const track of tracks) {
    if (limit !== null && emitted >= limit) {
      break;
    }
    rows.push(track.trackId + " " + track.mood + " " + String(track.score));
    emitted += 1;
  }
  const header = "OK LIST " + String(rows.length);
  return [header].concat(rows);
}

function describeFilters(mood, limit) {
  const pieces = [];
  if (mood !== null) {
    pieces.push("mood=" + mood);
  }
  if (limit !== null) {
    pieces.push("limit=" + String(limit));
  }
  if (pieces.length === 0) {
    return "all";
  }
  return pieces.join(",");
}

function summarizeIds(tracks) {
  if (tracks.length === 0) {
    return "-";
  }
  const names = [];
  let index = 0;
  while (index < tracks.length && index < 6) {
    names.push(tracks[index].trackId);
    index += 1;
  }
  let suffix = "";
  if (tracks.length > 6) {
    suffix = ",...";
  }
  return names.join(",") + suffix;
}

module.exports = {
  filterByMood, scanScore, resolveMood, formatShow, formatList,
  describeFilters, summarizeIds,
};
