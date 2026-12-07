"use strict";

const lexer = require("./lexer");
const domain = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");

const ALERT_THRESHOLD = 500000;
const REG_KEYS = ["id", "cat", "sent", "reads", "shares"];
const UPD_KEYS = ["id", "cat", "sent", "reads", "shares"];

function collectAlerts(article) {
  const heat = domain.computeHeat(article);
  return heat >= ALERT_THRESHOLD ? ["ALERT HOT " + article.hid + " " + String(heat)] : [];
}

function rejectUnknown(fields, allowed) {
  for (const key of Object.keys(fields)) {
    if (allowed.indexOf(key) < 0) return lexer.ERR_BAD_ARG;
  }
  return null;
}

function createOperationEngine(registry, journal) {
  const reg = registry === undefined || registry === null ? createRegistry() : registry;
  const log = journal === undefined || journal === null ? createJournal() : journal;

  function register(fields) {
    const unknown = rejectUnknown(fields, REG_KEYS);
    if (unknown) return { ok: false, lines: ["ERR " + unknown] };
    const missing = lexer.requireKeys(fields, REG_KEYS);
    if (missing) return { ok: false, lines: ["ERR " + missing] };
    const hid = fields.id;
    const cat = lexer.decodeCategory(fields.cat);
    if (cat.error) return { ok: false, lines: ["ERR " + cat.error] };
    const sent = lexer.decodeBounded(fields.sent, domain.SENT_MIN, domain.SENT_MAX);
    if (sent.error) return { ok: false, lines: ["ERR " + sent.error] };
    const reads = lexer.decodeBounded(fields.reads, 0, domain.READS_MAX);
    if (reads.error) return { ok: false, lines: ["ERR " + reads.error] };
    const shares = lexer.decodeBounded(fields.shares, 0, domain.SHARES_MAX);
    if (shares.error) return { ok: false, lines: ["ERR " + shares.error] };
    const built = domain.buildArticle(hid, cat.value, sent.value, reads.value, shares.value);
    if (built.error) return { ok: false, lines: ["ERR " + built.error] };
    if (!reg.add(built.article)) return { ok: false, lines: ["ERR DUP_ID"] };
    log.recordRegister(built.article);
    const lines = ["OK REGISTERED " + hid + " heat=" + String(domain.computeHeat(built.article))];
    return { ok: true, lines: lines.concat(collectAlerts(built.article)) };
  }

  function update(fields) {
    const unknown = rejectUnknown(fields, UPD_KEYS);
    if (unknown) return { ok: false, lines: ["ERR " + unknown] };
    if (!Object.prototype.hasOwnProperty.call(fields, "id")) {
      return { ok: false, lines: ["ERR " + lexer.ERR_SYNTAX] };
    }
    const hid = fields.id;
    const article = reg.get(hid);
    if (article === null) return { ok: false, lines: ["ERR NOT_FOUND"] };
    let cat = article.cat;
    let sent = article.sent;
    let reads = article.reads;
    let shares = article.shares;
    if (Object.prototype.hasOwnProperty.call(fields, "cat")) {
      const decoded = lexer.decodeCategory(fields.cat);
      if (decoded.error) return { ok: false, lines: ["ERR " + decoded.error] };
      cat = decoded.value;
    }
    if (Object.prototype.hasOwnProperty.call(fields, "sent")) {
      const decoded = lexer.decodeBounded(fields.sent, domain.SENT_MIN, domain.SENT_MAX);
      if (decoded.error) return { ok: false, lines: ["ERR " + decoded.error] };
      sent = decoded.value;
    }
    if (Object.prototype.hasOwnProperty.call(fields, "reads")) {
      const decoded = lexer.decodeBounded(fields.reads, 0, domain.READS_MAX);
      if (decoded.error) return { ok: false, lines: ["ERR " + decoded.error] };
      reads = decoded.value;
    }
    if (Object.prototype.hasOwnProperty.call(fields, "shares")) {
      const decoded = lexer.decodeBounded(fields.shares, 0, domain.SHARES_MAX);
      if (decoded.error) return { ok: false, lines: ["ERR " + decoded.error] };
      shares = decoded.value;
    }
    if (!domain.isValidBounds(sent, reads, shares)) {
      return { ok: false, lines: ["ERR " + lexer.ERR_BAD_ARG] };
    }
    const before = domain.snapshotOf(article);
    article.cat = cat;
    article.sent = sent;
    article.reads = reads;
    article.shares = shares;
    log.recordUpdate(article, before);
    const lines = ["OK UPDATED " + hid + " heat=" + String(domain.computeHeat(article))];
    return { ok: true, lines: lines.concat(collectAlerts(article)) };
  }

  function remove(fields) {
    const unknown = rejectUnknown(fields, ["id"]);
    if (unknown) return { ok: false, lines: ["ERR " + unknown] };
    if (!Object.prototype.hasOwnProperty.call(fields, "id")) {
      return { ok: false, lines: ["ERR " + lexer.ERR_SYNTAX] };
    }
    const article = reg.get(fields.id);
    if (article === null) return { ok: false, lines: ["ERR NOT_FOUND"] };
    reg.remove(fields.id);
    log.recordRemove(article);
    return { ok: true, lines: ["OK REMOVED " + fields.id] };
  }

  function undo(entry) {
    if (entry.kind === "reg") {
      reg.remove(entry.hid);
      return;
    }
    if (entry.kind === "upd") {
      const article = reg.get(entry.hid);
      if (article !== null) domain.restoreFrom(article, entry.before);
      return;
    }
    if (entry.kind === "rem") {
      const snap = entry.snap;
      const restored = domain.createArticle(snap.hid, snap.cat, snap.sent, snap.reads, snap.shares);
      restored.state = snap.state;
      if (!reg.has(snap.hid)) reg.forceAdd(restored);
    }
  }

  function rollback(fields) {
    const unknown = rejectUnknown(fields, ["n"]);
    if (unknown) return { ok: false, lines: ["ERR " + unknown] };
    let n = 1;
    if (Object.prototype.hasOwnProperty.call(fields, "n")) {
      const decoded = lexer.decodeBounded(fields.n, 1, log.cap());
      if (decoded.error) return { ok: false, lines: ["ERR " + decoded.error] };
      n = decoded.value;
    }
    const hint = log.replayHint(n);
    if (hint) return { ok: false, lines: ["ERR " + hint] };
    let applied = 0;
    while (applied < n) {
      const entry = log.pop();
      if (entry === null) break;
      undo(entry);
      applied += 1;
    }
    return { ok: true, lines: ["OK ROLLBACK " + String(applied) + " depth=" + String(log.depth())] };
  }

  return { register, update, remove, rollback, registry: reg, journal: log };
}

module.exports = { ALERT_THRESHOLD, createOperationEngine };
