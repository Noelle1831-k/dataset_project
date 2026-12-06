"use strict";

const MAX_TRACKS = 256;
const MAX_KEYS = 128;

class Track {
  constructor(id, name, kind) {
    this.id = id;
    this.name = name;
    this.kind = kind;
    this.frames = [];
  }

  keyCount() {
    return this.frames.length;
  }
}

function cloneTrack(track) {
  const copy = new Track(track.id, track.name, track.kind);
  for (const row of track.frames) {
    copy.frames.push([row[0], row[1], row[2], row[3]]);
  }
  return copy;
}

class Store {
  constructor() {
    this.tracks = [];
  }

  find(id) {
    for (const track of this.tracks) {
      if (track.id === id) {
        return track;
      }
    }
    return null;
  }

  findIndex(id) {
    for (let i = 0; i < this.tracks.length; i += 1) {
      if (this.tracks[i].id === id) {
        return i;
      }
    }
    return -1;
  }

  add(track) {
    if (this.tracks.length >= MAX_TRACKS) {
      return false;
    }
    this.tracks.push(track);
    return true;
  }

  removeAt(index) {
    if (index < 0 || index >= this.tracks.length) {
      return null;
    }
    return this.tracks.splice(index, 1)[0];
  }
}

function findKey(track, frame) {
  let index = 0;
  while (index < track.frames.length) {
    if (track.frames[index][0] === frame) {
      return index;
    }
    index += 1;
  }
  return -1;
}

function insertKey(track, frame, x, y, ease) {
  if (track.frames.length >= MAX_KEYS) {
    return false;
  }
  if (findKey(track, frame) >= 0) {
    return false;
  }
  const row = [frame, x, y, ease];
  track.frames.push(row);
  let i = track.frames.length - 1;
  while (i > 0 && track.frames[i - 1][0] > frame) {
    track.frames[i] = track.frames[i - 1];
    i -= 1;
  }
  track.frames[i] = row;
  return true;
}

function removeKey(track, frame) {
  const index = findKey(track, frame);
  if (index < 0) {
    return false;
  }
  track.frames.splice(index, 1);
  return true;
}

module.exports = {
  MAX_TRACKS,
  MAX_KEYS,
  Track,
  Store,
  cloneTrack,
  findKey,
  insertKey,
  removeKey,
};
