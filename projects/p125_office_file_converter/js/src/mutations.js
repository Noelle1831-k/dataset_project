"use strict";

const parser = require("./parser");
const storeModule = require("./store");

function buildRecord(cmd, jid, snap) {
  return { cmd: cmd, id: jid, snap: snap };
}

function cmdAdd(store, hist, args) {
  parser.expectArgs(args, 5);
  const jid = parser.validateId(args[0]);
  const pair = parser.resolveConversion(args[1], args[2]);
  const nbytes = parser.parseInteger(args[3], 1, parser.MAX_BYTES);
  const pages = parser.parseInteger(args[4], 1, parser.MAX_PAGES);
  if (store.has(jid)) {
    throw new parser.Err("DUP");
  }
  const job = storeModule.makeJob(jid, pair.src, pair.dst, nbytes, pages);
  store.put(job);
  hist.push(buildRecord("ADD", jid, null));
  return "OK ADD " + jid + " PENDING";
}

function cmdSet(store, hist, args) {
  parser.expectArgs(args, 2);
  const jid = parser.validateId(args[0]);
  const priority = parser.parseInteger(args[1], 0, 100);
  const job = store.mustGet(jid);
  const snap = store.snapshot(jid);
  job.priority = priority;
  hist.push(buildRecord("SET", jid, snap));
  return "OK SET " + jid + " " + priority;
}

function cmdRun(store, hist, args) {
  parser.expectArgs(args, 1);
  const jid = parser.validateId(args[0]);
  const job = store.mustGet(jid);
  if (job.status === "DONE") {
    throw new parser.Err("STATE");
  }
  const snap = store.snapshot(jid);
  const cost = parser.costOf(job.src, job.dst, job.bytes, job.pages);
  const quality = parser.qualityOf(job.dst, job.bytes);
  job.status = "DONE";
  job.cost = cost;
  job.quality = quality;
  hist.push(buildRecord("RUN", jid, snap));
  return "OK RUN " + jid + " " + cost + " " + quality;
}

function cmdDel(store, hist, args) {
  parser.expectArgs(args, 1);
  const jid = parser.validateId(args[0]);
  store.mustGet(jid);
  const snap = store.snapshot(jid);
  store.drop(jid);
  hist.push(buildRecord("DEL", jid, snap));
  return "OK DEL " + jid;
}

module.exports = { buildRecord, cmdAdd, cmdSet, cmdRun, cmdDel };
