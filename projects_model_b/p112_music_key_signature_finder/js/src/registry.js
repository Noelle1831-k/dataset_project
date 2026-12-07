"use strict";

const { createCliError } = require("./lexer");
const { validateTrack } = require("./domain");

function createRegistry() {
  const tracks = Object.create(null);
  let revision = 0;
  let totalNotes = 0;

  function contains(trackId) {
    return Object.prototype.hasOwnProperty.call(tracks, trackId);
  }

  function get(trackId) {
    return contains(trackId) ? tracks[trackId] : undefined;
  }

  function requireTrack(trackId) {
    const track = get(trackId);
    if (!track) throw createCliError("NOT_FOUND", "id=" + trackId);
    return track;
  }

  function add(track) {
    if (contains(track.trackId)) throw createCliError("CONFLICT", "id=" + track.trackId);
    tracks[track.trackId] = validateTrack(track);
    totalNotes += track.notes.length;
  }

  function replace(track) {
    const old = get(track.trackId);
    if (old) totalNotes -= old.notes.length;
    tracks[track.trackId] = validateTrack(track);
    totalNotes += track.notes.length;
  }

  function drop(trackId) {
    const old = get(trackId);
    if (old) {
      totalNotes -= old.notes.length;
      delete tracks[trackId];
    }
  }

  function updateNotes(trackId, notes) {
    const track = requireTrack(trackId);
    totalNotes += notes.length - track.notes.length;
    track.notes = notes.slice();
    track.analyzed = false;
    track.tonic = -1;
    track.mode = "";
    track.confidence = 0;
    track.signature = 0;
  }

  function bumpRevision() {
    revision += 1;
    return revision;
  }

  function activeIds() {
    return Object.keys(tracks).sort();
  }

  function allTracks() {
    return activeIds().map((trackId) => tracks[trackId]);
  }

  function count() {
    return Object.keys(tracks).length;
  }

  return {
    contains, get, requireTrack, add, replace, drop, updateNotes,
    bumpRevision, activeIds, allTracks, count,
    revision: () => revision,
    setRevision: (value) => { revision = value; },
    noteTotal: () => totalNotes,
  };
}

module.exports = { createRegistry };
