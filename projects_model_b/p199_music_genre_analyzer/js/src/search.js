"use strict";

const SORT_FIELDS = ["id", "confidence", "energy", "tempo"];

function matches(track, spec) {
  if (spec.genre !== undefined && track.genre !== spec.genre) {
    return false;
  }
  if (track.confidence < (spec.min_confidence !== undefined ? spec.min_confidence : 0)) {
    return false;
  }
  if (track.confidence > (spec.max_confidence !== undefined ? spec.max_confidence : 10000)) {
    return false;
  }
  if (track.energy < (spec.min_energy !== undefined ? spec.min_energy : 0)) {
    return false;
  }
  if (track.energy > (spec.max_energy !== undefined ? spec.max_energy : 100)) {
    return false;
  }
  if (spec.max_tempo !== undefined && track.tempo > spec.max_tempo) {
    return false;
  }
  return true;
}

function compareIds(left, right, direction) {
  const result = left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
  return direction === "desc" ? -result : result;
}

function orderTracks(tracks, field, direction) {
  if (field === "id") {
    return tracks.slice().sort((left, right) => compareIds(left, right, direction));
  }
  return tracks.slice().sort((left, right) => {
    if (left[field] !== right[field]) {
      if (direction === "desc") {
        return right[field] - left[field];
      }
      return left[field] - right[field];
    }
    return compareIds(left, right, "asc");
  });
}

function filterTracks(tracks, spec, sortField = "id", direction = "asc", limit) {
  const matched = tracks.filter((track) => matches(track, spec));
  const ordered = orderTracks(matched, sortField, direction);
  return limit === undefined ? ordered : ordered.slice(0, limit);
}

function leaderboard(tracks, metric = "confidence", genre = null, limit = 5) {
  const eligible = tracks.filter((track) => genre === null || track.genre === genre);
  const ordered = eligible.slice().sort((left, right) => {
    if (left[metric] !== right[metric]) {
      return right[metric] - left[metric];
    }
    return compareIds(left, right, "asc");
  });
  return { eligible, top: ordered.slice(0, limit) };
}

module.exports = { SORT_FIELDS, filterTracks, leaderboard };
