const parser = require("./parser");
const st = require("./store");
const analytics = require("./analytics");

function handleAdd(data, hist, toks) {
  if (toks.length !== 6) {
    return "ERR ARGS";
  }
  let res = parser.parseId(toks[1]);
  if (res[0] !== null) {
    return "ERR " + res[0];
  }
  const rid = res[1];
  res = parser.parseMode(toks[2]);
  if (res[0] !== null) {
    return "ERR " + res[0];
  }
  const mode = res[1];
  res = parser.parseInt10(toks[3], 1, 200000);
  if (res[0] !== null) {
    return "ERR " + res[0];
  }
  const dist = res[1];
  res = parser.parseInt10(toks[4], 0, 1439);
  if (res[0] !== null) {
    return "ERR " + res[0];
  }
  const start = res[1];
  res = parser.parseInt10(toks[5], 0, 100);
  if (res[0] !== null) {
    return "ERR " + res[0];
  }
  const traffic = res[1];
  if (data.has(rid)) {
    return "ERR DUP";
  }
  const dur = analytics.estimate(mode, dist, start, traffic);
  const rec = st.makeRecord(rid, mode, dist, start, traffic, dur);
  if (!data.insert(rec)) {
    return "ERR STATE";
  }
  hist.recordAdd(rid);
  return "OK " + rid + " " + dur;
}

function handleUpd(data, hist, toks) {
  if (toks.length !== 4) {
    return "ERR ARGS";
  }
  let res = parser.parseId(toks[1]);
  if (res[0] !== null) {
    return "ERR " + res[0];
  }
  const rid = res[1];
  res = parser.parseInt10(toks[2], 1, 200000);
  if (res[0] !== null) {
    return "ERR " + res[0];
  }
  const dist = res[1];
  res = parser.parseInt10(toks[3], 0, 100);
  if (res[0] !== null) {
    return "ERR " + res[0];
  }
  const traffic = res[1];
  const rec = data.get(rid);
  if (rec === null) {
    return "ERR NOENT";
  }
  const prev = st.snapshot(rec);
  rec.dist = dist;
  rec.traffic = traffic;
  rec.dur = analytics.estimate(rec.mode, dist, rec.start, traffic);
  rec.actual = null;
  hist.recordUpdate(prev);
  return "OK " + rid + " " + rec.dur;
}

function handleDel(data, hist, toks) {
  if (toks.length !== 2) {
    return "ERR ARGS";
  }
  const res = parser.parseId(toks[1]);
  if (res[0] !== null) {
    return "ERR " + res[0];
  }
  const rid = res[1];
  const rec = data.get(rid);
  if (rec === null) {
    return "ERR NOENT";
  }
  hist.recordDelete(st.snapshot(rec));
  data.remove(rid);
  return "OK " + rid;
}

function handleDone(data, hist, toks) {
  if (toks.length !== 3) {
    return "ERR ARGS";
  }
  let res = parser.parseId(toks[1]);
  if (res[0] !== null) {
    return "ERR " + res[0];
  }
  const rid = res[1];
  res = parser.parseInt10(toks[2], 0, 100000);
  if (res[0] !== null) {
    return "ERR " + res[0];
  }
  const actual = res[1];
  const rec = data.get(rid);
  if (rec === null) {
    return "ERR NOENT";
  }
  const prev = rec.actual;
  rec.actual = actual;
  hist.recordDone(rid, prev);
  return "OK " + rid + " " + (actual - rec.dur);
}

module.exports = { handleAdd, handleUpd, handleDel, handleDone };
