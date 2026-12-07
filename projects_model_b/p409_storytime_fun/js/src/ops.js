"use strict";

const { addRating, createStory, scoreStory, updateStory } = require("./domain");
const { missing, parseInteger } = require("./lexer");

const ALLOWED = {
  REGISTER: new Set(["id", "title", "theme", "pages", "min_age", "max_age"]),
  UPDATE: new Set(["id", "field", "value"]),
  REMOVE: new Set(["id"]),
  RATE: new Set(["id", "stars"]),
  ROLLBACK: new Set(["n"]),
  FILTER: new Set(["theme", "min_pages", "max_pages", "age", "status"]),
  LEADERBOARD: new Set(["limit"]),
  REPORT: new Set(),
  INSPECT: new Set(["id"]),
  EXIT: new Set(),
};

function acceptedKeys(command, pairs) {
  const allowed = ALLOWED[command];
  if (allowed === undefined) return false;
  return Object.keys(pairs).every((key) => allowed.has(key));
}

function createEngine(registry, journal) {
  function register(pairs) {
    for (const key of ["id", "title", "theme", "pages", "min_age", "max_age"]) {
      if (missing(pairs, key)) return ["ERR BAD_ARG"];
    }
    const values = ["pages", "min_age", "max_age"].map((key) => parseInteger(pairs[key]));
    if (values.some((value) => value === null)) return ["ERR BAD_ARG"];
    let story;
    try {
      story = createStory(pairs.id, pairs.title, pairs.theme, ...values);
    } catch (error) {
      return ["ERR BAD_ARG"];
    }
    if (registry.get(story.story_id) !== undefined) return ["ERR CONFLICT"];
    registry.add(story);
    journal.record("REGISTER", story.story_id, null, { ...story });
    return [`OK REGISTER id=${story.story_id} total=${registry.activeCount()}`];
  }

  function update(pairs) {
    if (["id", "field", "value"].some((key) => missing(pairs, key))) {
      return ["ERR BAD_ARG"];
    }
    const story = registry.get(pairs.id);
    if (story === undefined) return ["ERR NOT_FOUND"];
    let updated;
    try {
      updated = updateStory(story, pairs.field, pairs.value);
    } catch (error) {
      return ["ERR BAD_ARG"];
    }
    journal.record("UPDATE", story.story_id, { ...story }, { ...updated });
    registry.add(updated);
    return [`OK UPDATE id=${story.story_id} field=${pairs.field} value=${pairs.value}`];
  }

  function remove(pairs) {
    if (missing(pairs, "id")) return ["ERR BAD_ARG"];
    const story = registry.remove(pairs.id);
    if (story === undefined) return ["ERR NOT_FOUND"];
    journal.record("REMOVE", story.story_id, { ...story }, null);
    return [`OK REMOVE id=${story.story_id} total=${registry.activeCount()}`];
  }

  function rate(pairs) {
    if (missing(pairs, "id") || missing(pairs, "stars")) return ["ERR BAD_ARG"];
    const story = registry.get(pairs.id);
    if (story === undefined) return ["ERR NOT_FOUND"];
    const stars = parseInteger(pairs.stars);
    let updated;
    try {
      updated = addRating(story, stars);
    } catch (error) {
      return ["ERR BAD_ARG"];
    }
    journal.record("RATE", story.story_id, { ...story }, { ...updated });
    registry.add(updated);
    return [`OK RATE id=${story.story_id} stars=${stars} score=${scoreStory(updated)} ratings=${updated.rating_count}`];
  }

  function rollback(pairs) {
    if (missing(pairs, "n")) return ["ERR BAD_ARG"];
    const count = parseInteger(pairs.n);
    if (count === null || count < 1) return ["ERR BAD_ARG"];
    if (!journal.undo(registry, count)) return ["ERR EMPTY"];
    return [`OK ROLLBACK n=${count} active=${registry.activeCount()}`];
  }

  return { register, update, remove, rate, rollback };
}

module.exports = { ALLOWED, acceptedKeys, createEngine };
