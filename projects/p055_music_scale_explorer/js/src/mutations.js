"use strict";

const { Scale } = require("./store");

function addScale(store, sid, name, root, degrees) {
  if (store.get(sid) !== null) {
    return { ok: false, text: "ERR DUP", record: null };
  }
  if (store.isFull()) {
    return { ok: false, text: "ERR LIMIT", record: null };
  }
  const scale = new Scale(sid, name, root, degrees);
  store.insert(scale);
  return { ok: true, text: "OK ADD " + sid, record: { kind: "add", id: sid } };
}

function delScale(store, sid) {
  const gone = store.remove(sid);
  if (gone === null) {
    return { ok: false, text: "ERR NOTFOUND", record: null };
  }
  const record = { kind: "del", id: sid, snapshot: gone.copy() };
  return { ok: true, text: "OK DEL " + sid, record };
}

function transposeScale(store, sid, delta) {
  const scale = store.get(sid);
  if (scale === null) {
    return { ok: false, text: "ERR NOTFOUND", record: null };
  }
  const raw = scale.root + delta;
  scale.root = ((raw % 12) + 12) % 12;
  scale.rev += 1;
  const text = "OK TRANSPOSE " + sid + " " + String(scale.root);
  return { ok: true, text, record: { kind: "transpose", id: sid, delta } };
}

function playScale(store, sid, n) {
  const scale = store.get(sid);
  if (scale === null) {
    return { ok: false, text: "ERR NOTFOUND", record: null };
  }
  const parts = ["PLAY", sid];
  let idx = 0;
  while (idx < n) {
    parts.push(String(scale.noteAt(idx)));
    idx += 1;
  }
  scale.plays += 1;
  scale.rev += 1;
  return { ok: true, text: parts.join(" "), record: { kind: "play", id: sid } };
}

module.exports = { addScale, delScale, transposeScale, playScale };
