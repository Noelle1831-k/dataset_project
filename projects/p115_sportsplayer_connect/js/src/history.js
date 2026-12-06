"use strict";

const KIND_ADD = "ADD";
const KIND_UPDATE = "UPDATE";
const KIND_DEL = "DEL";
const KIND_BOOK = "BOOK";
const HISTORY_LIMIT = 600;


class Entry {
  constructor(kind) {
    this.kind = kind;
    this.pid = "";
    this.other = "";
    this.field = "";
    this.oldInt = 0;
    this.oldStr = "";
    this.oldStart = 0;
    this.oldEnd = 0;
    this.sid = 0;
  }
}


function makeAdd(pid) {
  const entry = new Entry(KIND_ADD);
  entry.pid = pid;
  return entry;
}


function makeUpdate(pid, field, oldInt, oldStr, oldStart, oldEnd) {
  const entry = new Entry(KIND_UPDATE);
  entry.pid = pid;
  entry.field = field;
  entry.oldInt = oldInt;
  entry.oldStr = oldStr;
  entry.oldStart = oldStart;
  entry.oldEnd = oldEnd;
  return entry;
}


function makeDelete(player) {
  const entry = new Entry(KIND_DEL);
  entry.pid = player.pid;
  entry.oldStr = player.sport;
  entry.oldInt = player.skill;
  entry.oldStart = player.start;
  entry.oldEnd = player.end;
  return entry;
}


function makeBook(sid, first, second) {
  const entry = new Entry(KIND_BOOK);
  entry.sid = sid;
  entry.pid = first;
  entry.other = second;
  return entry;
}


class History {
  constructor() {
    this.entries = [];
  }

  push(entry) {
    if (this.entries.length >= HISTORY_LIMIT) {
      this.entries.shift();
    }
    this.entries.push(entry);
  }

  undo(store) {
    if (this.entries.length === 0) {
      return "ERR EMPTY_HISTORY";
    }
    const entry = this.entries.pop();
    if (entry.kind === KIND_ADD) {
      store.removePlayer(entry.pid);
      return "OK UNDO ADD";
    }
    if (entry.kind === KIND_UPDATE) {
      const player = store.find(entry.pid);
      if (player === null) {
        return "ERR NO_ID";
      }
      if (entry.field === "skill") {
        player.skill = entry.oldInt;
      } else if (entry.field === "sport") {
        player.sport = entry.oldStr;
      } else if (entry.field === "window") {
        player.start = entry.oldStart;
        player.end = entry.oldEnd;
      }
      return "OK UNDO UPDATE";
    }
    if (entry.kind === KIND_DEL) {
      const restored = store.addPlayer(entry.pid, entry.oldStr, entry.oldInt,
        entry.oldStart, entry.oldEnd);
      if (restored === null) {
        return "ERR CAPACITY";
      }
      return "OK UNDO DEL";
    }
    if (entry.kind === KIND_BOOK) {
      const removed = store.removeSession(entry.sid);
      if (removed === 1) {
        const owners = [entry.pid, entry.other];
        for (let i = 0; i < owners.length; i += 1) {
          const holder = store.find(owners[i]);
          if (holder !== null && holder.games > 0) {
            holder.games -= 1;
          }
        }
      }
      return "OK UNDO BOOK";
    }
    return "ERR UNKNOWN_CMD";
  }
}


module.exports = {
  KIND_ADD, KIND_UPDATE, KIND_DEL, KIND_BOOK, HISTORY_LIMIT,
  Entry, makeAdd, makeUpdate, makeDelete, makeBook, History,
};
