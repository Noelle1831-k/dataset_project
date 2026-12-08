"use strict";

function createRegistry() {
  const tracks = new Map();
  const order = [];
  return {
    tracks,
    order,
    add(track) {
      if (tracks.has(track.trackId)) return false;
      tracks.set(track.trackId, track);
      order.push(track.trackId);
      return true;
    },
    get(trackId) {
      return tracks.get(trackId);
    },
    has(trackId) {
      return tracks.has(trackId);
    },
    allTracks() {
      const result = [];
      for (const trackId of order) result.push(tracks.get(trackId));
      return result;
    },
    count() {
      return tracks.size;
    },
  };
}

module.exports = { createRegistry };
