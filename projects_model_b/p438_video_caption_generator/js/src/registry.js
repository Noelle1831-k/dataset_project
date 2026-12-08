"use strict";
// Indexed repository created as a closure over its identifier map.

function createRegistry() {
  const byId = new Map();
  let mutations = 0;

  function add(video) {
    if (byId.has(video.vid)) return "EXISTS";
    byId.set(video.vid, video);
    mutations += 1;
    return null;
  }

  function get(vid) {
    return byId.get(vid);
  }

  function requireVideo(vid) {
    const video = byId.get(vid);
    if (video === undefined) return { video: undefined, error: "NOT_FOUND" };
    return { video, error: null };
  }

  function remove(vid) {
    const video = byId.get(vid);
    if (video !== undefined) {
      byId.delete(vid);
      mutations += 1;
    }
    return video;
  }

  function videos() {
    return Array.from(byId.keys()).sort().map((key) => byId.get(key));
  }

  function ids() {
    return Array.from(byId.keys()).sort();
  }

  function count() {
    return byId.size;
  }

  function cueCount() {
    let total = 0;
    for (const video of byId.values()) total += video.cues.length;
    return total;
  }

  function languages() {
    const seen = {};
    for (const video of byId.values()) {
      seen[video.lang] = (seen[video.lang] || 0) + 1;
    }
    return seen;
  }

  return { add, get, require: requireVideo, remove, videos, ids, count, cueCount, languages };
}

module.exports = { createRegistry };
