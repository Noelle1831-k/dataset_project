"use strict";

const lexer = require("./lexer");
const domain = require("./domain");
const registry = require("./registry");
const journal = require("./journal");
const search = require("./search");
const metrics = require("./metrics");

const REGISTER_KEYS = ["id", "lang", "tags", "score", "size"];
const UPDATE_KEYS = ["id", "score", "tags"];
const FILTER_KEYS = ["lang", "tag", "min", "max", "sort", "order", "limit"];
const DEFAULT_LIMIT = 10;
const LIMIT_MAX = 50;
const ROLLBACK_MAX = 4096;

const VERBS = ["REGISTER", "UPDATE", "REMOVE", "ROLLBACK", "FILTER", "LEADERBOARD", "REPORT"];

function ok(lines) {
  return { ok: true, lines };
}

function fail(code) {
  return { ok: false, code };
}

function own(fields, key) {
  return Object.prototype.hasOwnProperty.call(fields, key);
}

function createEngine() {
  const store = registry.createRegistry();
  const log = journal.createJournal();

  function doRegister(fields) {
    if (!lexer.checkKeys(fields, REGISTER_KEYS, REGISTER_KEYS)) {
      return fail("SYNTAX");
    }
    const sid = fields.id;
    if (!domain.isId(sid)) {
      return fail("ARG");
    }
    if (!domain.isLang(fields.lang)) {
      return fail("ARG");
    }
    const tags = domain.canonicalTags(fields.tags);
    if (tags === null) {
      return fail("ARG");
    }
    const score = lexer.decodeInt(fields.score, domain.SCORE_MIN, domain.SCORE_MAX);
    const size = lexer.decodeInt(fields.size, domain.SIZE_MIN, domain.SIZE_MAX);
    if (score === null || size === null) {
      return fail("ARG");
    }
    if (store.has(sid)) {
      return fail("EXISTS");
    }
    store.put(domain.createSnippet(sid, fields.lang, tags, score, size, 1));
    log.record("reg", sid, null);
    return ok(["OK REGISTER id=" + sid + " v=1 total=" + store.count()]);
  }

  function doUpdate(fields) {
    if (!lexer.checkKeys(fields, UPDATE_KEYS, ["id"])) {
      return fail("SYNTAX");
    }
    if (!own(fields, "score") && !own(fields, "tags")) {
      return fail("SYNTAX");
    }
    const sid = fields.id;
    if (!domain.isId(sid)) {
      return fail("ARG");
    }
    const snippet = store.get(sid);
    if (snippet === null) {
      return fail("NOT_FOUND");
    }
    let score = snippet.score;
    let tags = snippet.tags.slice();
    if (own(fields, "score")) {
      score = lexer.decodeInt(fields.score, domain.SCORE_MIN, domain.SCORE_MAX);
      if (score === null) {
        return fail("ARG");
      }
    }
    if (own(fields, "tags")) {
      tags = domain.canonicalTags(fields.tags);
      if (tags === null) {
        return fail("ARG");
      }
    }
    log.record("upd", sid, snippet.snapshot());
    const version = snippet.version + 1;
    store.put(domain.createSnippet(sid, snippet.lang, tags, score, snippet.size, version));
    return ok(["OK UPDATE id=" + sid + " v=" + version + " score=" + score + " tags=" + domain.joinTags(tags)]);
  }

  function doRemove(fields) {
    if (!lexer.checkKeys(fields, ["id"], ["id"])) {
      return fail("SYNTAX");
    }
    const sid = fields.id;
    if (!domain.isId(sid)) {
      return fail("ARG");
    }
    const snippet = store.get(sid);
    if (snippet === null) {
      return fail("NOT_FOUND");
    }
    log.record("rm", sid, snippet.snapshot());
    store.remove(sid);
    return ok(["OK REMOVE id=" + sid + " total=" + store.count()]);
  }

  function doRollback(fields) {
    if (!lexer.checkKeys(fields, ["n"], ["n"])) {
      return fail("SYNTAX");
    }
    const steps = lexer.decodeInt(fields.n, 1, ROLLBACK_MAX);
    if (steps === null) {
      return fail("ARG");
    }
    if (log.isEmpty()) {
      return fail("EMPTY");
    }
    if (steps > log.depth()) {
      return fail("RANGE");
    }
    let applied = 0;
    for (let step = 0; step < steps; step += 1) {
      const entry = log.popLast();
      if (entry === null) {
        break;
      }
      if (entry.kind === "reg") {
        store.remove(entry.sid);
      } else {
        store.put(domain.restoreSnippet(entry.snapshot));
      }
      applied += 1;
    }
    return ok(["OK ROLLBACK applied=" + applied + " total=" + store.count()]);
  }

  function doFilter(fields) {
    if (!lexer.checkKeys(fields, FILTER_KEYS, [])) {
      return fail("SYNTAX");
    }
    const sortKey = own(fields, "sort") ? fields.sort : "score";
    if (!domain.isSort(sortKey)) {
      return fail("ARG");
    }
    const order = own(fields, "order") ? fields.order : "desc";
    if (!domain.isOrder(order)) {
      return fail("ARG");
    }
    const limit = lexer.decodeInt(own(fields, "limit") ? fields.limit : String(DEFAULT_LIMIT), 0, LIMIT_MAX);
    if (limit === null) {
      return fail("ARG");
    }
    const lang = own(fields, "lang") ? fields.lang : null;
    if (lang !== null && !domain.isLang(lang)) {
      return fail("ARG");
    }
    const tag = own(fields, "tag") ? fields.tag : null;
    if (tag !== null && !domain.isTag(tag)) {
      return fail("ARG");
    }
    let low = domain.SCORE_MIN;
    if (own(fields, "min")) {
      low = lexer.decodeInt(fields.min, domain.SCORE_MIN, domain.SCORE_MAX);
      if (low === null) {
        return fail("ARG");
      }
    }
    let high = domain.SCORE_MAX;
    if (own(fields, "max")) {
      high = lexer.decodeInt(fields.max, domain.SCORE_MIN, domain.SCORE_MAX);
      if (high === null) {
        return fail("ARG");
      }
    }
    if (low > high) {
      return fail("ARG");
    }
    const query = search.createQuery(lang, tag, low, high, sortKey, order, limit);
    return ok(search.renderFilter(store.records(), query));
  }

  function doLeaderboard(fields) {
    if (!lexer.checkKeys(fields, ["k"], ["k"])) {
      return fail("SYNTAX");
    }
    const top = lexer.decodeInt(fields.k, 1, 20);
    if (top === null) {
      return fail("ARG");
    }
    return ok(search.renderLeaderboard(store.records(), top));
  }

  function doReport(fields) {
    if (!lexer.checkKeys(fields, [], [])) {
      return fail("SYNTAX");
    }
    return ok(metrics.renderReport(store));
  }

  function dispatch(verb, fields) {
    if (verb === "REGISTER") {
      return doRegister(fields);
    }
    if (verb === "UPDATE") {
      return doUpdate(fields);
    }
    if (verb === "REMOVE") {
      return doRemove(fields);
    }
    if (verb === "ROLLBACK") {
      return doRollback(fields);
    }
    if (verb === "FILTER") {
      return doFilter(fields);
    }
    if (verb === "LEADERBOARD") {
      return doLeaderboard(fields);
    }
    if (verb === "REPORT") {
      return doReport(fields);
    }
    return fail("UNKNOWN");
  }

  return {
    dispatch,
    store,
    log,
    replayDepth() {
      return log.depth();
    },
  };
}

module.exports = { createEngine, ok, fail, VERBS, DEFAULT_LIMIT, LIMIT_MAX, ROLLBACK_MAX };
