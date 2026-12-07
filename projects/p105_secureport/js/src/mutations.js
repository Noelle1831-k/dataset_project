"use strict";

const parser = require("./parser");
const store = require("./store");
const history = require("./history");

function addPort(registry, hist, args) {
  if (args.length !== 5) {
    return ["ERR ARG"];
  }
  const pid = args[0];
  if (!parser.validId(pid)) {
    return ["ERR ARG"];
  }
  const proto = args[2];
  if (!parser.validProto(proto)) {
    return ["ERR PROTO"];
  }
  const action = args[3];
  if (!parser.validAction(action)) {
    return ["ERR ACTION"];
  }
  const port = parser.parseInteger(args[1]);
  const score = parser.parseInteger(args[4]);
  if (port === null || score === null) {
    return ["ERR INT"];
  }
  if (!parser.portInRange(port) || !parser.scoreInRange(score)) {
    return ["ERR RANGE"];
  }
  if (store.findById(registry, pid) !== null) {
    return ["ERR DUP"];
  }
  if (store.findByBinding(registry, port, proto) !== null) {
    return ["ERR BUSY"];
  }
  if (store.isFull(registry)) {
    return ["ERR FULL"];
  }
  const item = store.newPort(pid, port, proto, action, score);
  store.insertPort(registry, item);
  history.push(hist, "ADD", pid, store.copyPort(item));
  return ["OK ADD " + pid + " " + port + " " + proto + " " + action + " " + score];
}

function updatePort(registry, hist, args) {
  if (args.length !== 3) {
    return ["ERR ARG"];
  }
  const pid = args[0];
  const field = args[1];
  const value = args[2];
  if (!parser.validId(pid)) {
    return ["ERR ARG"];
  }
  const item = store.findById(registry, pid);
  if (item === null) {
    return ["ERR NOENT"];
  }
  if (parser.FIELDS.indexOf(field) < 0) {
    return ["ERR FIELD"];
  }
  const snapshot = store.copyPort(item);
  let shown = value;
  if (field === "score") {
    const score = parser.parseInteger(value);
    if (score === null) {
      return ["ERR INT"];
    }
    if (!parser.scoreInRange(score)) {
      return ["ERR RANGE"];
    }
    item.score = score;
    shown = String(score);
  } else if (field === "action") {
    if (!parser.validAction(value)) {
      return ["ERR ACTION"];
    }
    item.action = value;
  } else {
    if (!parser.validProto(value)) {
      return ["ERR PROTO"];
    }
    if (value !== item.proto) {
      const other = store.findByBinding(registry, item.port, value);
      if (other !== null) {
        return ["ERR BUSY"];
      }
    }
    item.proto = value;
  }
  history.push(hist, "UPD", pid, snapshot);
  return ["OK UPD " + pid + " " + field + " " + shown];
}

function deletePort(registry, hist, args) {
  if (args.length !== 1) {
    return ["ERR ARG"];
  }
  const pid = args[0];
  if (!parser.validId(pid)) {
    return ["ERR ARG"];
  }
  const item = store.findById(registry, pid);
  if (item === null) {
    return ["ERR NOENT"];
  }
  const snapshot = store.copyPort(item);
  store.removePort(registry, pid);
  history.push(hist, "DEL", pid, snapshot);
  return ["OK DEL " + pid];
}

function connect(registry, hist, args) {
  if (args.length !== 3) {
    return ["ERR ARG"];
  }
  const pid = args[0];
  if (!parser.validId(pid)) {
    return ["ERR ARG"];
  }
  const item = store.findById(registry, pid);
  if (item === null) {
    return ["ERR NOENT"];
  }
  const nbytes = parser.parseInteger(args[1]);
  if (nbytes === null) {
    return ["ERR INT"];
  }
  if (!parser.bytesInRange(nbytes)) {
    return ["ERR RANGE"];
  }
  const verdict = args[2];
  if (!parser.validVerdict(verdict)) {
    return ["ERR VERDICT"];
  }
  const snapshot = store.copyPort(item);
  item.hits += 1;
  item.bytes += nbytes;
  if (verdict === "DENY") {
    item.denied += 1;
    let raised = item.score + 4 + Math.floor(nbytes / 512);
    if (raised > parser.MAX_SCORE) {
      raised = parser.MAX_SCORE;
    }
    item.score = raised;
    if (item.action === "ALLOW" && raised >= 700) {
      item.action = "BLOCK";
    }
  } else {
    item.accepted += 1;
    if (item.score > 0) {
      item.score -= 1;
    }
  }
  history.push(hist, "CONN", pid, snapshot);
  return ["OK CONN " + pid + " " + item.hits + " " + item.score + " " + item.action];
}

module.exports = { addPort, updatePort, deletePort, connect };
