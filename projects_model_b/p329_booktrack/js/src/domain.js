"use strict";

const { protocolError } = require("./lexer");

const STATUS_WANT = 0;
const STATUS_READING = 1;
const STATUS_READ = 2;
const MAX_PAGES = 1000000;
const STATUS_NAMES = { [STATUS_WANT]: "want", [STATUS_READING]: "reading", [STATUS_READ]: "read" };
const STATUS_VALUES = { want: STATUS_WANT, reading: STATUS_READING, read: STATUS_READ };

function createProfile(user, name, goal) {
  if (user.length > 31 || name.length > 63 || goal < 1 || goal > MAX_PAGES) {
    throw protocolError("RANGE");
  }
  return { user, name, goal };
}

function createEntry(user, book, title, total, pages, status) {
  if (user.length > 31 || book.length > 31 || title.length > 63) {
    throw protocolError("RANGE");
  }
  if (total < 1 || total > MAX_PAGES || pages < 0 || pages > total) {
    throw protocolError("RANGE");
  }
  if (!Object.prototype.hasOwnProperty.call(STATUS_NAMES, status)) {
    throw protocolError("RANGE");
  }
  if (status === STATUS_READ && pages !== total) throw protocolError("RANGE");
  if (status === STATUS_WANT && pages !== 0) throw protocolError("RANGE");
  return { user, book, title, total, pages, status };
}

function parseStatus(text) {
  if (!Object.prototype.hasOwnProperty.call(STATUS_VALUES, text)) {
    throw protocolError("STATE");
  }
  return STATUS_VALUES[text];
}

function statusName(status) {
  return STATUS_NAMES[status];
}

function entryPct(entry) {
  return Math.floor((entry.pages * 100) / entry.total);
}

module.exports = {
  STATUS_WANT,
  STATUS_READING,
  STATUS_READ,
  MAX_PAGES,
  createProfile,
  createEntry,
  parseStatus,
  statusName,
  entryPct,
};
