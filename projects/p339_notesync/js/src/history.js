"use strict";

// Undo stack and version-control commands (HIST / RESTORE / UNDO).

const parser = require("./parser");
const storeMod = require("./store");

class History {
  constructor() {
    this.frames = [];
  }

  push(st) {
    this.frames.push(st.snapshot());
    while (this.frames.length > storeMod.UNDO_CAP) {
      this.frames.shift();
    }
  }

  pop() {
    if (this.frames.length === 0) {
      return null;
    }
    return this.frames.pop();
  }

  depth() {
    return this.frames.length;
  }
}

function handleHist(st, argv) {
  if (argv.length !== 1) {
    return ["ERR ARG"];
  }
  const nid = argv[0];
  if (!parser.validIdent(nid, 16)) {
    return ["ERR ARG"];
  }
  const note = storeMod.findNote(st, nid);
  if (note === null) {
    return ["ERR NOTFOUND"];
  }
  const out = [];
  for (const entry of note.versions) {
    out.push(`VER ${entry[0]} ${entry[1]}`);
  }
  out.push(`HIST ${nid} ${note.versions.length}`);
  return out;
}

function handleRestore(st, hist, argv) {
  if (argv.length !== 2) {
    return ["ERR ARG"];
  }
  const [nid, rawSeq] = argv;
  if (!parser.validIdent(nid, 16)) {
    return ["ERR ARG"];
  }
  const seq = parser.parseUint(rawSeq, 1000000);
  if (seq === null) {
    return ["ERR ARG"];
  }
  const note = storeMod.findNote(st, nid);
  if (note === null) {
    return ["ERR NOTFOUND"];
  }
  const body = note.findVersion(seq);
  if (body === null) {
    return ["ERR NOVER"];
  }
  hist.push(st);
  note.body = body;
  note.record(body);
  note.rev += 1;
  note.modSeq = st.nextSeq();
  st.bump("restore", 1);
  return [`OK RESTORE ${nid} ${note.rev}`];
}

function handleUndo(st, hist, argv) {
  if (argv.length !== 0) {
    return ["ERR ARG"];
  }
  const snap = hist.pop();
  if (snap === null) {
    return ["ERR NOUNDO"];
  }
  st.restoreSnapshot(snap);
  return [`OK UNDO ${st.liveCount()}`];
}

module.exports = { History, handleHist, handleRestore, handleUndo };
