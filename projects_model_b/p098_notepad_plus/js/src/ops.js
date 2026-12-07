"use strict";
const lexer = require("./lexer");
const { createDocument } = require("./domain");

function failure(code) {
  return { ok: false, lines: [], code };
}

function createOperationEngine(registry, journal) {
  function create(fields) {
    const allowed = new Set(["id", "title", "theme", "text", "status"]);
    if (!lexer.cleanKeys(fields, allowed)) return failure("ARG");
    if (!lexer.requireFields(fields, ["id", "title", "theme"])) return failure("ARG");
    const docId = fields.id;
    const title = fields.title;
    const theme = fields.theme;
    const status = fields.status === undefined ? "active" : fields.status;
    const rawText = fields.text === undefined ? "" : fields.text;
    if (!lexer.idOk(docId) || !lexer.titleOk(title)) return failure("ARG");
    if (!lexer.themeOk(theme) || !lexer.statusOk(status)) return failure("DOMAIN");
    if (!lexer.textTokenOk(rawText)) return failure("RANGE");
    if (registry.get(docId) !== undefined) return failure("EXISTS");
    const doc = createDocument(docId, title, theme, status, lexer.decodeText(rawText));
    registry.add(doc);
    return { ok: true, lines: [
      `OK CREATE id=${doc.docId} rev=${doc.revision} chars=${doc.chars()} words=${doc.words()}`,
    ], code: null };
  }

  function edit(fields) {
    const allowed = new Set(["id", "mode", "text", "pos", "find", "with", "count"]);
    if (!lexer.cleanKeys(fields, allowed)) return failure("ARG");
    if (!lexer.requireFields(fields, ["id", "mode"])) return failure("ARG");
    const doc = registry.get(fields.id);
    if (doc === undefined) return failure("NOT_FOUND");
    const mode = fields.mode;
    const modes = ["append", "prepend", "insert", "replace", "delete", "archive", "unarchive"];
    if (!modes.includes(mode)) return failure("ARG");
    if (doc.status === "archived" && mode !== "unarchive") return failure("ARCHIVED");
    let newText = doc.text;
    let newStatus = doc.status;
    if (mode === "append" || mode === "prepend" || mode === "insert") {
      if (!lexer.requireFields(fields, ["text"])) return failure("ARG");
      if (!lexer.textTokenOk(fields.text)) return failure("RANGE");
      const piece = lexer.decodeText(fields.text);
      if (piece.length === 0) return failure("ARG");
      if (mode === "append") {
        newText = doc.text + piece;
      } else if (mode === "prepend") {
        newText = piece + doc.text;
      } else {
        const pos = lexer.parseInteger(fields.pos, 0, doc.text.length);
        if (pos === null) return failure("ARG");
        newText = doc.text.slice(0, pos) + piece + doc.text.slice(pos);
      }
    } else if (mode === "replace") {
      if (!lexer.requireFields(fields, ["find"])) return failure("ARG");
      if (!Object.prototype.hasOwnProperty.call(fields, "with")) return failure("ARG");
      if (!lexer.textTokenOk(fields.find) || !lexer.textTokenOk(fields.with)) return failure("ARG");
      const find = lexer.decodeText(fields.find);
      if (find.length === 0) return failure("ARG");
      const at = doc.text.indexOf(find);
      if (at < 0) return failure("NO_MATCH");
      newText = doc.text.slice(0, at) + lexer.decodeText(fields.with) + doc.text.slice(at + find.length);
    } else if (mode === "delete") {
      const count = lexer.parseInteger(fields.count, 1, doc.text.length);
      if (count === null) return failure("RANGE");
      newText = doc.text.slice(0, doc.text.length - count);
    } else if (mode === "archive") {
      if (doc.status === "archived") return failure("ARCHIVED");
      newStatus = "archived";
    } else {
      if (doc.status === "active") return failure("ARG");
      newStatus = "active";
    }
    if (newText.length > lexer.MAX_TEXT) return failure("RANGE");
    journal.record(doc, mode);
    doc.text = newText;
    doc.status = newStatus;
    doc.revision += 1;
    return { ok: true, lines: [
      `OK EDIT id=${doc.docId} mode=${mode} rev=${doc.revision} chars=${doc.chars()} ` +
      `words=${doc.words()} score=${doc.score()}`,
    ], code: null };
  }

  function undo(fields) {
    if (!lexer.cleanKeys(fields, new Set(["id", "steps"]))) return failure("ARG");
    if (!lexer.requireFields(fields, ["id"])) return failure("ARG");
    const steps = lexer.parseInteger(fields.steps === undefined ? "1" : fields.steps, 1, 20);
    if (steps === null) return failure("ARG");
    const doc = registry.get(fields.id);
    if (doc === undefined) return failure("NOT_FOUND");
    const replayed = journal.undo(doc, steps);
    if (replayed === 0) return failure("EMPTY");
    return { ok: true, lines: [
      `OK UNDO id=${doc.docId} rev=${doc.revision} chars=${doc.chars()} ` +
      `words=${doc.words()} score=${doc.score()}`,
    ], code: null };
  }

  function remove(fields) {
    if (!lexer.cleanKeys(fields, new Set(["id"]))) return failure("ARG");
    if (!lexer.requireFields(fields, ["id"])) return failure("ARG");
    const docId = fields.id;
    if (!registry.remove(docId)) return failure("NOT_FOUND");
    journal.discard(docId);
    return { ok: true, lines: [`OK REMOVE id=${docId}`], code: null };
  }

  return { create, edit, undo, remove };
}

module.exports = { createOperationEngine };
