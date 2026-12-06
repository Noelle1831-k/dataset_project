"use strict";

const MAX_SONGS = 512;
const MAX_PLAYLISTS = 64;
const MAX_TRACKS = 64;
const MAX_HISTORY = 128;

function newStore() {
  return {
    songs: new Map(),
    playlists: new Map(),
    history: [],
  };
}

function makeSong(sid, title, genre, mood, energy, dur, pop) {
  return { id: sid, title, genre, mood, energy, dur, pop };
}

function makePlaylist(pid, name, mood, genre) {
  return { id: pid, name, mood, genre, tracks: [] };
}

function addSong(store, song) {
  if (store.songs.size >= MAX_SONGS) {
    return false;
  }
  store.songs.set(song.id, song);
  return true;
}

function getSong(store, sid) {
  return store.songs.get(sid);
}

function removeSong(store, sid) {
  const song = store.songs.get(sid);
  if (song === undefined) {
    return null;
  }
  store.songs.delete(sid);
  const placements = [];
  for (const [pid, playlist] of store.playlists) {
    const kept = [];
    for (let idx = 0; idx < playlist.tracks.length; idx += 1) {
      const trackId = playlist.tracks[idx];
      if (trackId === sid) {
        placements.push([pid, idx]);
      } else {
        kept.push(trackId);
      }
    }
    playlist.tracks = kept;
  }
  return { song, placements };
}

function restoreSong(store, song, placements) {
  store.songs.set(song.id, song);
  const ordered = placements.slice().sort((left, right) => left[1] - right[1]);
  for (const [pid, idx] of ordered) {
    const playlist = store.playlists.get(pid);
    if (playlist === undefined) {
      continue;
    }
    if (idx >= playlist.tracks.length) {
      playlist.tracks.push(song.id);
    } else {
      playlist.tracks.splice(idx, 0, song.id);
    }
  }
}

function addPlaylist(store, playlist) {
  if (store.playlists.size >= MAX_PLAYLISTS) {
    return false;
  }
  store.playlists.set(playlist.id, playlist);
  return true;
}

function getPlaylist(store, pid) {
  return store.playlists.get(pid);
}

function removePlaylist(store, pid) {
  const playlist = store.playlists.get(pid);
  if (playlist === undefined) {
    return null;
  }
  store.playlists.delete(pid);
  return playlist;
}

function setField(song, field, value) {
  song[field] = value;
}

module.exports = {
  MAX_SONGS,
  MAX_PLAYLISTS,
  MAX_TRACKS,
  MAX_HISTORY,
  newStore,
  makeSong,
  makePlaylist,
  addSong,
  getSong,
  removeSong,
  restoreSong,
  addPlaylist,
  getPlaylist,
  removePlaylist,
  setField,
};
