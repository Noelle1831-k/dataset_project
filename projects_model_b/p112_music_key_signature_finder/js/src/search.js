"use strict";

function compareIds(left, right) {
  if (left.trackId < right.trackId) return -1;
  if (left.trackId > right.trackId) return 1;
  return 0;
}

function filterTracks(tracks, mode, tonic, minConfidence) {
  const rows = [];
  for (const track of tracks) {
    if (!track.analyzed) continue;
    if (mode !== null && mode !== undefined && track.mode !== mode) continue;
    if (tonic !== null && tonic !== undefined && track.tonic !== tonic) continue;
    if (track.confidence < minConfidence) continue;
    rows.push(track);
  }
  rows.sort(compareIds);
  return rows;
}

function leaderboard(tracks, limit, mode) {
  const rows = [];
  for (const track of tracks) {
    if (!track.analyzed) continue;
    if (mode !== null && mode !== undefined && track.mode !== mode) continue;
    rows.push(track);
  }
  rows.sort((left, right) => {
    if (left.confidence !== right.confidence) return right.confidence - left.confidence;
    if (left.notes.length !== right.notes.length) return right.notes.length - left.notes.length;
    return compareIds(left, right);
  });
  return rows.slice(0, limit);
}

module.exports = { filterTracks, leaderboard };
