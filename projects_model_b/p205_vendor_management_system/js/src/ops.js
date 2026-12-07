"use strict";

const domain = require("./domain");
const lexer = require("./lexer");

function fail(code, detail) {
  return ["ERR " + code + " " + detail];
}

function unknownFields(kv, allowed) {
  const keys = Object.keys(kv);
  keys.sort();
  for (let index = 0; index < keys.length; index += 1) {
    if (allowed.indexOf(keys[index]) < 0) return keys[index];
  }
  return null;
}

function opRegister(reg, jrn, tok) {
  if (tok.pos.length !== 0) return fail("SYNTAX", "register takes key=value fields only");
  const bad = unknownFields(tok.kv, ["id", "name", "tier", "category", "spend"]);
  if (bad !== null) return fail("ARG", "unknown field " + bad);
  const need = ["id", "name", "tier", "category", "spend"];
  for (let index = 0; index < need.length; index += 1) {
    if (tok.kv[need[index]] === undefined) return fail("ARG", "missing " + need[index]);
  }
  const vid = tok.kv.id;
  if (!lexer.validIdent(vid, domain.MAX_ID)) return fail("ARG", "invalid id");
  if (!lexer.validCell(tok.kv.name, domain.MAX_NAME)) return fail("ARG", "invalid name");
  if (!lexer.validCell(tok.kv.category, domain.MAX_CATEGORY)) {
    return fail("ARG", "invalid category");
  }
  const tier = lexer.decodeInt(tok.kv.tier, domain.TIER_MIN, domain.TIER_MAX);
  if (!tier.ok) return fail("RANGE", "tier out of range");
  const spend = lexer.decodeInt(tok.kv.spend, 0, domain.SPEND_MAX);
  if (!spend.ok) return fail("RANGE", "spend out of range");
  if (reg.has(vid)) return fail("DUPLICATE", "id " + vid);
  jrn.record("REGISTER", reg.snapshot());
  const vendor = domain.createVendor(vid, tok.kv.name, tier.value, tok.kv.category, spend.value, reg.nextSeq());
  reg.insert(vendor);
  return ["OK REGISTER id=" + vid + " tier=" + tier.value + " spend=" + spend.value
    + " status=" + vendor.status];
}

function opUpdate(reg, jrn, tok) {
  if (tok.pos.length !== 1) return fail("SYNTAX", "update needs exactly one id");
  const vid = tok.pos[0];
  const kv = tok.kv;
  if (Object.keys(kv).length === 0) return fail("ARG", "no fields supplied");
  const bad = unknownFields(kv, domain.UPDATE_FIELDS);
  if (bad !== null) return fail("ARG", "unknown field " + bad);
  const vendor = reg.get(vid);
  if (vendor === undefined) return fail("NOT_FOUND", "id " + vid);
  let changes = 0;
  let name = vendor.name;
  let tier = vendor.tier;
  let category = vendor.category;
  let spend = vendor.spend;
  let status = vendor.status;
  if (kv.name !== undefined) {
    if (!lexer.validCell(kv.name, domain.MAX_NAME)) return fail("ARG", "invalid name");
    name = kv.name;
    changes += 1;
  }
  if (kv.tier !== undefined) {
    const decoded = lexer.decodeInt(kv.tier, domain.TIER_MIN, domain.TIER_MAX);
    if (!decoded.ok) return fail("RANGE", "tier out of range");
    tier = decoded.value;
    changes += 1;
  }
  if (kv.category !== undefined) {
    if (!lexer.validCell(kv.category, domain.MAX_CATEGORY)) return fail("ARG", "invalid category");
    category = kv.category;
    changes += 1;
  }
  if (kv.spend !== undefined) {
    const decoded = lexer.decodeInt(kv.spend, 0, domain.SPEND_MAX);
    if (!decoded.ok) return fail("RANGE", "spend out of range");
    spend = decoded.value;
    changes += 1;
  }
  if (kv.reason !== undefined && kv.status === undefined) return fail("ARG", "reason without status");
  if (kv.status !== undefined) {
    if (!domain.validStatus(kv.status)) return fail("ARG", "unknown status");
    status = kv.status;
    if (status === domain.STATUS_SUSPENDED) {
      const reason = kv.reason === undefined ? "" : kv.reason;
      if (reason.length < 3) return fail("POLICY", "suspension requires reason");
    }
    changes += 1;
  }
  if (changes === 0) return fail("ARG", "no effective change");
  jrn.record("UPDATE", reg.snapshot());
  vendor.name = name;
  vendor.tier = tier;
  vendor.category = category;
  reg.respend(vendor, spend);
  reg.restatus(vendor, status);
  return ["OK UPDATE id=" + vid + " fields=" + changes + " status=" + vendor.status
    + " perf=" + vendor.perf() + " risk=" + vendor.risk()];
}

function opRemove(reg, jrn, tok) {
  if (tok.pos.length !== 1 || Object.keys(tok.kv).length !== 0) {
    return fail("SYNTAX", "remove needs exactly one id");
  }
  const vid = tok.pos[0];
  if (!reg.has(vid)) return fail("NOT_FOUND", "id " + vid);
  jrn.record("REMOVE", reg.snapshot());
  reg.drop(vid);
  return ["OK REMOVE id=" + vid + " remaining=" + reg.count()];
}

function opRate(reg, jrn, tok) {
  if (tok.pos.length !== 1) return fail("SYNTAX", "rate needs exactly one id");
  const vid = tok.pos[0];
  const bad = unknownFields(tok.kv, ["score"]);
  if (bad !== null) return fail("ARG", "unknown field " + bad);
  if (tok.kv.score === undefined) return fail("ARG", "missing score");
  const decoded = lexer.decodeInt(tok.kv.score, 0, domain.SCORE_MAX);
  if (!decoded.ok) return fail("RANGE", "score out of range");
  const vendor = reg.get(vid);
  if (vendor === undefined) return fail("NOT_FOUND", "id " + vid);
  const blocked = domain.checkRatingPolicy(vendor.status);
  if (blocked !== null) return fail(blocked, "vendor suspended");
  jrn.record("RATE", reg.snapshot());
  vendor.scores.push(decoded.value);
  const oldStatus = vendor.status;
  const newStatus = domain.nextStatus(oldStatus, decoded.value, vendor.spend, vendor.scores);
  reg.restatus(vendor, newStatus);
  const alerts = [];
  if (decoded.value < 40) alerts.push("ALERT LOW_SCORE id=" + vid + " score=" + decoded.value);
  if (newStatus !== oldStatus && newStatus === "PROBATION") {
    alerts.push("ALERT PROBATION id=" + vid + " perf=" + vendor.perf());
  }
  if (newStatus !== oldStatus && newStatus === "SUSPENDED") {
    alerts.push("ALERT SUSPENDED id=" + vid + " spend=" + vendor.spend);
  }
  const head = "OK RATE id=" + vid + " score=" + decoded.value + " perf=" + vendor.perf()
    + " status=" + vendor.status + " alerts=" + alerts.length;
  return [head].concat(alerts);
}

function opRollback(reg, jrn, tok) {
  if (tok.pos.length !== 0) return fail("SYNTAX", "rollback takes n only");
  const bad = unknownFields(tok.kv, ["n"]);
  if (bad !== null) return fail("ARG", "unknown field " + bad);
  if (tok.kv.n === undefined) return fail("ARG", "missing n");
  const decoded = lexer.decodeInt(tok.kv.n, 1, 10000);
  if (!decoded.ok) return fail("RANGE", "n out of range");
  if (!jrn.canRollback(decoded.value)) {
    return fail("ROLLBACK", "only " + jrn.depth() + " snapshots available");
  }
  const result = jrn.rollback(decoded.value);
  if (result.snapshot !== null) reg.restore(result.snapshot);
  return ["OK ROLLBACK steps=" + result.count + " vendors=" + reg.count()];
}

module.exports = { fail, unknownFields, opRegister, opUpdate, opRemove, opRate, opRollback };
