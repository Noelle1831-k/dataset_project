"use strict";

const fs = require("fs");
const domain = require("./domain");
const lexer = require("./lexer");
const metrics = require("./metrics");
const ops = require("./ops");
const { createRegistry } = require("./registry");
const search = require("./search");
const { createJournal } = require("./journal");

const FILTER_KEYS = ["book", "status", "tag", "min", "max", "sort", "order", "limit"];

function handleFilter(registry, request) {
  for (let i = 0; i < request.keys.length; i += 1) {
    if (FILTER_KEYS.indexOf(request.keys[i]) < 0) {
      return ["ERR KEY"];
    }
  }
  const query = search.createQuery();
  if (request.pairs.book !== undefined) {
    query.book = lexer.decodeIdent(request.pairs.book);
    if (query.book === null) {
      return ["ERR ARG"];
    }
  }
  if (request.pairs.status !== undefined) {
    query.status = domain.statusOf(request.pairs.status);
    if (query.status === null) {
      return ["ERR ARG"];
    }
  }
  if (request.pairs.tag !== undefined) {
    query.tags = lexer.decodeTags(request.pairs.tag);
    if (query.tags === null) {
      return ["ERR ARG"];
    }
  }
  if (request.pairs.min !== undefined) {
    query.minWords = lexer.decodeInt(request.pairs.min, 0, domain.MAX_WORDS);
    if (query.minWords === null) {
      return ["ERR ARG"];
    }
  }
  if (request.pairs.max !== undefined) {
    query.maxWords = lexer.decodeInt(request.pairs.max, 0, domain.MAX_WORDS);
    if (query.maxWords === null) {
      return ["ERR ARG"];
    }
  }
  if (request.pairs.sort !== undefined) {
    query.sort = request.pairs.sort.toLowerCase();
    if (search.SORT_KEYS.indexOf(query.sort) < 0) {
      return ["ERR ARG"];
    }
  }
  if (request.pairs.order !== undefined) {
    query.order = request.pairs.order.toLowerCase();
    if (search.ORDERS.indexOf(query.order) < 0) {
      return ["ERR ARG"];
    }
  }
  if (request.pairs.limit !== undefined) {
    query.limit = lexer.decodeInt(request.pairs.limit, 1, search.MAX_LIMIT);
    if (query.limit === null) {
      return ["ERR ARG"];
    }
  }
  const matched = search.scanNotes(registry.allNotes(), query);
  const ordered = search.orderNotes(matched, query.sort, query.order === "desc");
  const shown = ordered.slice(0, query.limit);
  const stats = metrics.evaluateMetrics(matched);
  const lines = [metrics.renderHeader("FILTER", [
    ["count", matched.length],
    ["shown", shown.length],
    ["mean", stats.mean],
    ["median", stats.median],
    ["p90", stats.p90],
  ])];
  shown.forEach((note) => lines.push(domain.noteLine(note)));
  return lines;
}

function handleLeaderboard(registry, request) {
  for (let i = 0; i < request.keys.length; i += 1) {
    if (["k", "book", "status"].indexOf(request.keys[i]) < 0) {
      return ["ERR KEY"];
    }
  }
  if (request.pairs.k === undefined) {
    return ["ERR ARG"];
  }
  const count = lexer.decodeInt(request.pairs.k, 1, search.MAX_LIMIT);
  if (count === null) {
    return ["ERR ARG"];
  }
  const query = search.createQuery();
  if (request.pairs.book !== undefined) {
    query.book = lexer.decodeIdent(request.pairs.book);
    if (query.book === null) {
      return ["ERR ARG"];
    }
  }
  if (request.pairs.status !== undefined) {
    query.status = domain.statusOf(request.pairs.status);
    if (query.status === null) {
      return ["ERR ARG"];
    }
  }
  const candidates = search.scanNotes(registry.allNotes(), query);
  const stats = metrics.evaluateMetrics(candidates);
  const picks = search.rankNotes(candidates, count);
  const lines = [metrics.renderHeader("LEADERBOARD", [
    ["count", picks.length],
    ["scanned", candidates.length],
    ["mean", stats.mean],
    ["median", stats.median],
    ["p90", stats.p90],
  ])];
  picks.forEach((note, index) => {
    lines.push("RANK " + (index + 1) + " id=" + note.nid + " words=" + note.words
      + " tags=" + domain.tagText(note));
  });
  return lines;
}

function dispatch(state, request) {
  if (request.verb === "REGISTER") {
    return state.engine.register(request);
  }
  if (request.verb === "UPDATE") {
    return state.engine.update(request);
  }
  if (request.verb === "ARCHIVE") {
    return state.engine.archive(request);
  }
  if (request.verb === "RESTORE") {
    return state.engine.restore(request);
  }
  if (request.verb === "ROLLBACK") {
    return state.engine.rollback(request);
  }
  if (request.verb === "FILTER") {
    return handleFilter(state.registry, request);
  }
  if (request.verb === "LEADERBOARD") {
    return handleLeaderboard(state.registry, request);
  }
  return ["ERR CMD"];
}

function run(text) {
  const registry = createRegistry();
  const journal = createJournal();
  const state = { registry, journal, engine: ops.createEngine(registry, journal) };
  const source = text.split("\n");
  const out = [];
  for (let i = 0; i < source.length; i += 1) {
    const raw = source[i];
    if (raw.trim().length === 0) {
      continue;
    }
    const parsed = lexer.parseLine(raw);
    if (!parsed.ok) {
      out.push(parsed.error);
      continue;
    }
    if (parsed.request.verb === "EXIT" || parsed.request.verb === "QUIT") {
      break;
    }
    dispatch(state, parsed.request).forEach((line) => out.push(line));
  }
  return out.length > 0 ? out.join("\n") + "\n" : "";
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  process.stdout.write(run(text));
  return 0;
}

if (require.main === module) {
  process.exit(main());
}

module.exports = { dispatch, handleFilter, handleLeaderboard, run };
