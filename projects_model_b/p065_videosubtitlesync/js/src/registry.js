// Indexed repository closure with lifecycle counters and snapshots.
const { cloneTrack, createTrack } = require("./domain");

function createRegistry() {
  let items = new Map();
  let created = 0;
  let removed = 0;

  function add(track) {
    if (items.has(track.id)) throw new Error("duplicate track");
    items.set(track.id, track);
    created += 1;
  }

  function put(track) {
    items.set(track.id, track);
  }

  function exists(id) {
    return items.has(id);
  }

  function get(id) {
    return items.get(id) || null;
  }

  function remove(id) {
    if (!items.has(id)) return null;
    const track = items.get(id);
    items.delete(id);
    removed += 1;
    return track;
  }

  function count() {
    return items.size;
  }

  function tracks() {
    return Array.from(items.values()).sort((left, right) => {
      if (left.id < right.id) return -1;
      if (left.id > right.id) return 1;
      return 0;
    });
  }

  function snapshot() {
    const captured = {};
    for (const [id, track] of items) {
      captured[id] = cloneTrack(track);
    }
    return { tracks: captured, created, removed };
  }

  function restore(saved) {
    items = new Map();
    for (const id of Object.keys(saved.tracks)) {
      const value = saved.tracks[id];
      items.set(id, createTrack(value.id, value.lang, value.cues, value.offset, value.confidence));
    }
    created = saved.created;
    removed = saved.removed;
  }

  function counters() {
    return { created, removed };
  }

  return { add, put, exists, get, remove, count, tracks, snapshot, restore, counters };
}

module.exports = { createRegistry };
