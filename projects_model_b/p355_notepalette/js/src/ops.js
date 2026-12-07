"use strict";

const { CATEGORIES, LAYOUTS, ROLES, createColor, newPalette } = require("./domain");
const { checkKeys, parseEnum, parseHex, parseUint, parseWord } = require("./lexer");

function createOperationEngine(registry, journal) {
  function bad() {
    return { ok: false, code: "BAD_ARG" };
  }
  return {
    create(opts) {
      let pid;
      let name;
      let category;
      let layout;
      try {
        checkKeys(opts, ["id", "name", "category", "layout"]);
        pid = parseWord(opts.id, 12);
        name = parseWord(opts.name, 16);
        category = parseEnum(opts.category, CATEGORIES);
        layout = parseEnum(opts.layout, LAYOUTS);
      } catch (error) {
        if (error.name === "LexError") return bad();
        throw error;
      }
      if (registry.has(pid)) return { ok: false, code: "DUP_ID" };
      registry.add(newPalette(pid, name, category, layout));
      journal.attach(pid);
      return { ok: true, line: "OK CREATE " + pid };
    },
    add(opts) {
      let pid;
      let token;
      let role;
      let note;
      try {
        checkKeys(opts, ["id", "hex", "role"], ["note"]);
        pid = parseWord(opts.id, 12);
        token = parseHex(opts.hex);
        role = parseEnum(opts.role, ROLES);
        note = parseWord(opts.note === undefined ? "-" : opts.note, 20);
      } catch (error) {
        return bad();
      }
      const palette = registry.get(pid);
      if (palette === undefined) return { ok: false, code: "NOT_FOUND" };
      if (palette.colors.length >= 32) return { ok: false, code: "LIMIT" };
      palette.colors.push(createColor(token, role, note));
      journal.record(pid, palette.colors);
      return { ok: true, line: "OK ADD " + pid + " " + palette.colors.length + " " + token };
    },
    update(opts) {
      let pid;
      let idx;
      let field;
      let value;
      try {
        checkKeys(opts, ["id", "idx", "field", "value"]);
        pid = parseWord(opts.id, 12);
        idx = parseUint(opts.idx, 1, 32);
        field = parseEnum(opts.field, ["hex", "role", "note"]);
        value = opts.value;
      } catch (error) {
        return bad();
      }
      const palette = registry.get(pid);
      if (palette === undefined) return { ok: false, code: "NOT_FOUND" };
      if (idx > palette.colors.length) return { ok: false, code: "RANGE" };
      const old = palette.colors[idx - 1];
      let next;
      try {
        if (field === "hex") next = createColor(parseHex(value), old.role, old.note);
        if (field === "role") next = Object.assign({}, old, { role: parseEnum(value, ROLES) });
        if (field === "note") next = Object.assign({}, old, { note: parseWord(value, 20) });
      } catch (error) {
        return bad();
      }
      palette.colors[idx - 1] = next;
      journal.record(pid, palette.colors);
      return { ok: true, line: "OK UPDATE " + pid + " " + idx + " " + field };
    },
    remove(opts) {
      let pid;
      let idx;
      try {
        checkKeys(opts, ["id", "idx"]);
        pid = parseWord(opts.id, 12);
        idx = parseUint(opts.idx, 1, 32);
      } catch (error) {
        return bad();
      }
      const palette = registry.get(pid);
      if (palette === undefined) return { ok: false, code: "NOT_FOUND" };
      if (idx > palette.colors.length) return { ok: false, code: "RANGE" };
      const removed = palette.colors.splice(idx - 1, 1)[0];
      journal.record(pid, palette.colors);
      return { ok: true, line: "OK REMOVE " + pid + " " + idx + " " + removed.hex };
    },
    reorder(opts) {
      let pid;
      let source;
      let target;
      try {
        checkKeys(opts, ["id", "from", "to"]);
        pid = parseWord(opts.id, 12);
        source = parseUint(opts.from, 1, 32);
        target = parseUint(opts.to, 1, 32);
      } catch (error) {
        return bad();
      }
      const palette = registry.get(pid);
      if (palette === undefined) return { ok: false, code: "NOT_FOUND" };
      if (source > palette.colors.length || target > palette.colors.length) {
        return { ok: false, code: "RANGE" };
      }
      const swatch = palette.colors.splice(source - 1, 1)[0];
      palette.colors.splice(target - 1, 0, swatch);
      journal.record(pid, palette.colors);
      return { ok: true, line: "OK REORDER " + pid + " " + source + " " + target };
    },
    rollback(opts) {
      let pid;
      let steps;
      try {
        checkKeys(opts, ["id", "steps"]);
        pid = parseWord(opts.id, 12);
        steps = parseUint(opts.steps, 1, 1000);
      } catch (error) {
        return bad();
      }
      const palette = registry.get(pid);
      if (palette === undefined) return { ok: false, code: "NOT_FOUND" };
      const state = journal.rollback(pid, steps);
      if (state === null) return { ok: false, code: "RANGE" };
      palette.colors = state;
      return { ok: true, line: "OK ROLLBACK " + pid + " " + steps + " " + state.length };
    },
  };
}

module.exports = { createOperationEngine };
