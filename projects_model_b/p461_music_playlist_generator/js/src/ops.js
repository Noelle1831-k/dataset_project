"use strict";

const { GENRES, MOODS, checkedSong, editSong, DomainError } = require("./domain");
const { enforceKeys, readInt, textField } = require("./lexer");

const EDITABLE = ["title", "artist", "genre", "mood", "bpm", "duration", "energy", "rating"];
const REGISTER_KEYS = ["id", "title", "artist", "genre", "mood", "bpm", "duration", "energy", "rating"];

function createOperations(registry, journal) {
  function register(fields) {
    enforceKeys(fields, REGISTER_KEYS, REGISTER_KEYS);
    const songId = textField(fields, "id");
    const values = {
      id: songId,
      title: textField(fields, "title"),
      artist: textField(fields, "artist"),
      genre: textField(fields, "genre"),
      mood: textField(fields, "mood"),
      bpm: readInt(fields, "bpm", 40, 200, null, true),
      duration: readInt(fields, "duration", 10, 600, null, true),
      energy: readInt(fields, "energy", 0, 100, null, true),
      rating: readInt(fields, "rating", 0, 100, null, true),
    };
    if (registry.contains(songId)) throw new DomainError("DUPLICATE");
    const song = checkedSong(values);
    registry.put(song);
    journal.record("REGISTER", song.id, null);
    return "OK REGISTER id=" + song.id;
  }

  function update(fields) {
    if (!Object.prototype.hasOwnProperty.call(fields, "id") || Object.keys(fields).length < 2) {
      throw new DomainError("SYNTAX");
    }
    enforceKeys(fields, ["id", ...EDITABLE]);
    const songId = textField(fields, "id");
    const song = registry.get(songId);
    if (song === null) throw new DomainError("NOT_FOUND");
    let edited = song;
    let count = 0;
    for (const field of EDITABLE) {
      if (!Object.prototype.hasOwnProperty.call(fields, field)) continue;
      let value;
      if (field === "title" || field === "artist" || field === "genre" || field === "mood") {
        value = textField(fields, field);
      } else if (field === "bpm") {
        value = readInt(fields, field, 40, 200, null, true);
      } else if (field === "duration") {
        value = readInt(fields, field, 10, 600, null, true);
      } else {
        value = readInt(fields, field, 0, 100, null, true);
      }
      edited = editSong(edited, field, value);
      count += 1;
    }
    journal.record("UPDATE", songId, song);
    registry.put(edited);
    return `OK UPDATE id=${songId} fields=${count}`;
  }

  function remove(fields) {
    enforceKeys(fields, ["id"], ["id"]);
    const songId = textField(fields, "id");
    const song = registry.get(songId);
    if (song === null) throw new DomainError("NOT_FOUND");
    registry.remove(songId);
    journal.record("REMOVE", songId, song);
    return "OK REMOVE id=" + songId;
  }

  function rollback(fields) {
    enforceKeys(fields, ["steps"], ["steps"]);
    const steps = readInt(fields, "steps", 1, 1000, null, true);
    const reverted = journal.replay(registry, steps);
    return `ROLLBACK reverted=${reverted} remaining=${journal.remaining()}`;
  }

  return { register, update, remove, rollback };
}

module.exports = { EDITABLE, REGISTER_KEYS, createOperations };
