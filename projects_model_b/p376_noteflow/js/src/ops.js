/* Stateful mutation operations and policy enforcement. */
"use strict";

const { COLORS, MAX_WORDS, FlowError, makeNote } = require("./domain");
const { parseId, parseInteger, parseText, splitPair } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");

function parseOptions(tokens, allowed, required = []) {
  const accepted = new Set(allowed);
  const values = {};
  for (const token of tokens) {
    const [key, value] = splitPair(token);
    if (!accepted.has(key) || Object.prototype.hasOwnProperty.call(values, key)) {
      throw new FlowError("BAD_FIELD");
    }
    values[key] = value;
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(values, key)) {
      throw new FlowError("MISSING_ARGS");
    }
  }
  return values;
}

function createEngine() {
  let registry = createRegistry();
  const journal = createJournal();
  let sequence = 0;

  function commit() {
    journal.record(registry);
    sequence += 1;
  }

  const engine = {
    get registry() {
      return registry;
    },
    create(args) {
      if (args.length < 5) throw new FlowError("MISSING_ARGS");
      const ident = parseId(args[0]);
      const fields = parseOptions(args.slice(1),
        ["title", "color", "priority", "words"],
        ["title", "color", "priority", "words"]);
      const title = parseText(fields.title);
      if (!COLORS.includes(fields.color)) throw new FlowError("BAD_VALUE");
      const priority = parseInteger(fields.priority, 1, 5);
      const words = parseInteger(fields.words, 0, MAX_WORDS);
      if (registry.getAny(ident) !== null) throw new FlowError("EXISTS");
      const note = makeNote(ident, title, fields.color, priority, words, sequence);
      commit();
      registry.add(note);
      return "OK CREATE " + ident;
    },
    update(args) {
      if (args.length < 2) throw new FlowError("MISSING_ARGS");
      const ident = parseId(args[0]);
      const fields = parseOptions(args.slice(1),
        ["title", "color", "priority", "words"]);
      const note = registry.getActive(ident);
      if (note === null) throw new FlowError("NOT_FOUND");
      if (Object.keys(fields).length === 0) throw new FlowError("MISSING_ARGS");
      let title = note.title;
      let color = note.color;
      let priority = note.priority;
      let words = note.words;
      if ("title" in fields) title = parseText(fields.title);
      if ("color" in fields) {
        color = fields.color;
        if (!COLORS.includes(color)) throw new FlowError("BAD_VALUE");
      }
      if ("priority" in fields) priority = parseInteger(fields.priority, 1, 5);
      if ("words" in fields) words = parseInteger(fields.words, 0, MAX_WORDS);
      commit();
      note.title = title;
      note.color = color;
      note.priority = priority;
      note.words = words;
      return "OK UPDATE " + ident;
    },
    remove(args) {
      if (args.length !== 1) throw new FlowError("MISSING_ARGS");
      const ident = parseId(args[0]);
      const note = registry.getActive(ident);
      if (note === null) throw new FlowError("NOT_FOUND");
      commit();
      note.active = false;
      return "OK REMOVE " + ident;
    },
    link(args) {
      if (args.length !== 2) throw new FlowError("MISSING_ARGS");
      const source = parseId(args[0]);
      const target = parseId(args[1]);
      if (source === target) throw new FlowError("SELF_LINK");
      if (!registry.getActive(source) || !registry.getActive(target)) {
        throw new FlowError("NOT_FOUND");
      }
      if (registry.hasLink(source, target)) throw new FlowError("LINK_EXISTS");
      commit();
      registry.addLink(source, target);
      return "OK LINK " + source + " " + target;
    },
    rollback(args) {
      if (args.length !== 1) throw new FlowError("MISSING_ARGS");
      const count = parseInteger(args[0], 0, 1000000);
      const restored = journal.rollback(count);
      if (restored !== null) registry = restored;
      return "OK ROLLBACK " + count;
    },
  };
  return engine;
}

module.exports = { createEngine, parseOptions };
