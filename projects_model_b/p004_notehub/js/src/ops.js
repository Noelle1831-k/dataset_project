"use strict";
// Stateful mutation service: validate fully, snapshot, then apply.
const domain = require("./domain");
const lexer = require("./lexer");
const REGISTER_KEYS = ["title", "lang", "topic", "score", "status", "tag"];
const UPDATE_KEYS = ["id", "title", "lang", "topic", "score", "status", "tag"];

function createOperations(registry, journal) {
  function firstFailure(results) {
    return results.find((result) => !result.ok) || null;
  }

  function register(fields) {
    if (!lexer.checkKeys(fields, REGISTER_KEYS)) return { ok: false, code: "ARG" };
    const title = lexer.textField(fields, "title");
    const topic = lexer.textField(fields, "topic");
    const lang = lexer.textField(fields, "lang");
    const tag = lexer.textField(fields, "tag", false, "general");
    const status = lexer.textField(fields, "status", false, "draft");
    const score = lexer.intField(fields, "score", 0, 100);
    const failed = firstFailure([title, topic, lang, tag, status, score]);
    if (failed) return failed;
    if (!domain.isLang(lang.value) || !domain.isStatus(status.value)) {
      return { ok: false, code: "ARG" };
    }
    const snapshot = registry.snapshot();
    journal.record(snapshot);
    const noteId = registry.allocateId();
    const note = domain.createNote(noteId, {
      title: title.value, lang: lang.value, topic: topic.value,
      score: String(score.value), status: status.value, tag: tag.value,
    });
    registry.add(note);
    return { ok: true, lines: [`OK id=${noteId}`] };
  }

  function update(fields) {
    if (!lexer.checkKeys(fields, UPDATE_KEYS)) return { ok: false, code: "ARG" };
    const id = lexer.intField(fields, "id", 1, Number.MAX_SAFE_INTEGER);
    if (!id.ok) return id;
    const note = registry.get(id.value);
    if (note === undefined) return { ok: false, code: "NOT_FOUND" };
    const mutable = UPDATE_KEYS.filter(
      (key) => key !== "id" && Object.prototype.hasOwnProperty.call(fields, key)
    );
    if (mutable.length === 0) return { ok: false, code: "ARG" };
    const title = lexer.textField(fields, "title", false, note.title);
    const topic = lexer.textField(fields, "topic", false, note.topic);
    const lang = lexer.textField(fields, "lang", false, note.lang);
    const tag = lexer.textField(fields, "tag", false, note.tag);
    const status = lexer.textField(fields, "status", false, note.status);
    const score = lexer.intField(fields, "score", 0, 100, false, note.score);
    const failed = firstFailure([title, topic, lang, tag, status, score]);
    if (failed) return failed;
    if (!domain.isLang(lang.value) || !domain.isStatus(status.value)) {
      return { ok: false, code: "ARG" };
    }
    if (!domain.canTransition(note.status, status.value)) {
      return { ok: false, code: "STATE" };
    }
    const snapshot = registry.snapshot();
    journal.record(snapshot);
    const candidate = domain.cloneNote(note);
    candidate.title = title.value;
    candidate.topic = topic.value;
    candidate.lang = lang.value;
    candidate.tag = tag.value;
    candidate.status = status.value;
    candidate.score = score.value;
    candidate.rev += 1;
    registry.replace(candidate);
    return { ok: true, lines: [`OK id=${candidate.id} rev=${candidate.rev}`] };
  }

  function remove(fields) {
    if (!lexer.checkKeys(fields, ["id"])) return { ok: false, code: "ARG" };
    const id = lexer.intField(fields, "id", 1, Number.MAX_SAFE_INTEGER);
    if (!id.ok) return id;
    const note = registry.get(id.value);
    if (note === undefined) return { ok: false, code: "NOT_FOUND" };
    const snapshot = registry.snapshot();
    journal.record(snapshot);
    registry.remove(note.id);
    return { ok: true, lines: [`OK removed=${note.id}`] };
  }

  function rollback(fields) {
    if (!lexer.checkKeys(fields, ["steps"])) return { ok: false, code: "ARG" };
    const steps = lexer.intField(fields, "steps", 1, 64, false, 1);
    if (!steps.ok) return steps;
    const replay = journal.rollback(steps.value, registry.restore);
    if (!replay.ok) return replay;
    return { ok: true, lines: [
      `OK rolled=${replay.steps} history=${replay.history}`,
    ] };
  }

  return { register, update, remove, rollback };
}

module.exports = { createOperations };
