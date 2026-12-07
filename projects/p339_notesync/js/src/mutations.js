"use strict";

// State transitions: create, edit, retag, delete and device synchronisation.

const parser = require("./parser");
const query = require("./query");
const storeMod = require("./store");

function handleCreate(st, hist, argv) {
  if (argv.length !== 4) {
    return ["ERR ARG"];
  }
  const [nid, title, body, tag] = argv;
  if (!parser.validIdent(nid, 16)) {
    return ["ERR ARG"];
  }
  if (!parser.validToken(title, 24) || !parser.validToken(body, 64)) {
    return ["ERR ARG"];
  }
  if (!parser.validIdent(tag, 16)) {
    return ["ERR ARG"];
  }
  if (storeMod.findNote(st, nid) !== null) {
    return ["ERR EXISTS"];
  }
  if (st.liveCount() >= storeMod.MAX_NOTES) {
    return ["ERR CAP"];
  }
  hist.push(st);
  const stamp = st.nextSeq();
  st.put(new storeMod.Note(nid, title, body, tag, stamp));
  st.bump("create", 1);
  return [`OK CREATE ${nid} 1`];
}

function handleEdit(st, hist, argv) {
  if (argv.length !== 2) {
    return ["ERR ARG"];
  }
  const [nid, body] = argv;
  if (!parser.validIdent(nid, 16) || !parser.validToken(body, 64)) {
    return ["ERR ARG"];
  }
  const note = storeMod.findNote(st, nid);
  if (note === null) {
    return ["ERR NOTFOUND"];
  }
  hist.push(st);
  note.body = body;
  note.record(body);
  note.rev += 1;
  note.modSeq = st.nextSeq();
  st.bump("edit", 1);
  return [`OK EDIT ${nid} ${note.rev}`];
}

function handleTag(st, hist, argv) {
  if (argv.length !== 2) {
    return ["ERR ARG"];
  }
  const [nid, tag] = argv;
  if (!parser.validIdent(nid, 16) || !parser.validIdent(tag, 16)) {
    return ["ERR ARG"];
  }
  const note = storeMod.findNote(st, nid);
  if (note === null) {
    return ["ERR NOTFOUND"];
  }
  hist.push(st);
  note.tag = tag;
  note.rev += 1;
  note.modSeq = st.nextSeq();
  st.bump("tag", 1);
  return [`OK TAG ${nid} ${note.rev}`];
}

function handleDel(st, hist, argv) {
  if (argv.length !== 1) {
    return ["ERR ARG"];
  }
  const nid = argv[0];
  if (!parser.validIdent(nid, 16)) {
    return ["ERR ARG"];
  }
  if (st.get(nid) === null) {
    return ["ERR NOTFOUND"];
  }
  hist.push(st);
  st.remove(nid);
  st.bump("del", 1);
  return [`OK DEL ${nid}`];
}

function handleSync(st, argv) {
  if (argv.length !== 1) {
    return ["ERR ARG"];
  }
  const device = argv[0];
  if (!parser.validIdent(device, 16)) {
    return ["ERR ARG"];
  }
  if (!Object.prototype.hasOwnProperty.call(st.devices, device)) {
    if (Object.keys(st.devices).length >= storeMod.MAX_DEVICES) {
      return ["ERR CAP"];
    }
    st.devices[device] = 0;
  }
  let cursor = st.devices[device];
  const pending = query.pendingForDevice(st, cursor);
  const out = [];
  let count = 0;
  for (const note of pending) {
    if (note.modSeq <= cursor) {
      continue;
    }
    out.push(`SYNC ${note.id} ${note.rev}`);
    count += 1;
    cursor = note.modSeq;
  }
  st.devices[device] = st.seq;
  st.bump("sync", 1);
  st.bump("synced", count);
  out.push(`SYNC END ${count}`);
  return out;
}

module.exports = { handleCreate, handleEdit, handleTag, handleDel, handleSync };
