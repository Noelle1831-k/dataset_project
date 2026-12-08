// Stateful mutation policies and query delegation for snippet commands.
"use strict";

const {
  MAX_TITLE,
  MAX_BODY,
  MAX_DESC,
  normalizeTags,
  buildSnippet,
} = require("./domain");
const {
  CommandError,
  requireKeys,
  tokenText,
  parseIntArg,
} = require("./lexer");
const { runSearch } = require("./search");
const { buildReport } = require("./metrics");

function has(args, key) {
  return Object.prototype.hasOwnProperty.call(args, key);
}

function createOperationEngine(registry, journal) {
  function register(args) {
    requireKeys(args, ["id", "title", "body", "tags"], ["desc"]);
    const tags = normalizeTags(args.tags);
    const desc = tokenText(has(args, "desc") ? args.desc : "-", 1, MAX_DESC);
    const item = buildSnippet(args.id, args.title, args.body, desc, tags,
      registry.nextSeq());
    if (registry.has(item.id)) {
      throw new CommandError("EXISTS");
    }
    registry.add(item);
    journal.record("REGISTER", item);
    return [`OK REGISTER ${item.id} score=${item.score}`];
  }

  function update(args) {
    requireKeys(args, ["id"], ["title", "body", "tags", "desc"]);
    if (Object.keys(args).length === 1) {
      throw new CommandError("ARG");
    }
    const old = registry.get(args.id);
    const title = tokenText(has(args, "title") ? args.title : old.title,
      1, MAX_TITLE);
    const body = tokenText(has(args, "body") ? args.body : old.body,
      1, MAX_BODY);
    const desc = tokenText(has(args, "desc") ? args.desc : old.desc,
      1, MAX_DESC);
    const tags = has(args, "tags") ? normalizeTags(args.tags) : old.tags.slice();
    const candidate = buildSnippet(old.id, title, body, desc, tags, old.seq);
    candidate.rev = old.rev + 1;
    registry.replace(candidate);
    journal.record("UPDATE", old);
    return [`OK UPDATE ${candidate.id} score=${candidate.score} rev=${candidate.rev}`];
  }

  function remove(args) {
    requireKeys(args, ["id"]);
    const old = registry.get(args.id);
    registry.remove(old.id);
    journal.record("REMOVE", old);
    return [`OK REMOVE ${old.id}`];
  }

  function decodeSteps(args) {
    if (!has(args, "steps")) {
      return 1;
    }
    const raw = args.steps;
    if (raw.length > 4 || !/^[0-9]+$/.test(raw)) {
      throw new CommandError("ARG");
    }
    const value = Number(raw);
    if (value < 1 || value > 256) {
      throw new CommandError("ARG");
    }
    return value;
  }

  function rollback(args) {
    requireKeys(args, [], ["steps"]);
    const applied = journal.rollback(registry, decodeSteps(args));
    return [`OK ROLLBACK steps=${applied}`];
  }

  function search(args) {
    return runSearch(registry.allItems(), args);
  }

  function report(args) {
    return buildReport(registry.allItems(), args);
  }

  function inspect(args) {
    requireKeys(args, ["id"]);
    const item = registry.get(args.id);
    return [`SNIPPET id=${item.id} title=${item.title} body=${item.body} ` +
      `len=${item.body.length} tags=${item.tags.length ? item.tags.join(",") : "-"} ` +
      `desc=${item.desc} score=${item.score} rev=${item.rev} seq=${item.seq}`];
  }

  return { register, update, remove, rollback, search, report, inspect, decodeSteps };
}

module.exports = { createOperationEngine, has, parseIntArg };
