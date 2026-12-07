"use strict";

const KINDS = ["STAR", "PLANET", "MOON", "COMET", "ASTEROID", "DWARF"];
const ID_PATTERN = /^[A-Z][A-Z0-9_]{1,15}$/;
const NAME_PATTERN = /^[A-Za-z0-9_-]{1,20}$/;
const CMD_PATTERN = /^[A-Z]+$/;

class ProtocolError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const text = line.trim();
  if (text === "") {
    return null;
  }
  const parts = text.split(" ");
  for (let i = 0; i < parts.length; i += 1) {
    if (parts[i] === "") {
      throw new ProtocolError("ERR SYNTAX");
    }
  }
  const cmd = parts[0].toUpperCase();
  if (!CMD_PATTERN.test(cmd)) {
    throw new ProtocolError("ERR SYNTAX");
  }
  return { cmd: cmd, args: parts.slice(1) };
}

function decodeInt(raw, low, high) {
  if (typeof raw !== "string" || raw === "") {
    throw new ProtocolError("ERR BAD_VALUE");
  }
  if (!/^[0-9]+$/.test(raw)) {
    throw new ProtocolError("ERR BAD_VALUE");
  }
  if (raw.length > 1 && raw[0] === "0") {
    throw new ProtocolError("ERR BAD_VALUE");
  }
  const value = parseInt(raw, 10);
  if (value < low || value > high) {
    throw new ProtocolError("ERR BAD_VALUE");
  }
  return value;
}

function decodeId(raw) {
  if (typeof raw !== "string" || !ID_PATTERN.test(raw)) {
    throw new ProtocolError("ERR BAD_ID");
  }
  return raw;
}

function decodeName(raw) {
  if (typeof raw !== "string" || !NAME_PATTERN.test(raw)) {
    throw new ProtocolError("ERR BAD_NAME");
  }
  return raw;
}

function decodeKind(raw) {
  if (typeof raw !== "string" || !KINDS.includes(raw.toUpperCase())) {
    throw new ProtocolError("ERR BAD_KIND");
  }
  return raw.toUpperCase();
}

function decodeFlag(raw) {
  if (raw === "0") {
    return 0;
  }
  if (raw === "1") {
    return 1;
  }
  throw new ProtocolError("ERR BAD_VALUE");
}

module.exports = {
  KINDS,
  ProtocolError,
  tokenize,
  decodeInt,
  decodeId,
  decodeName,
  decodeKind,
  decodeFlag
};
