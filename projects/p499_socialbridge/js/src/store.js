"use strict";

class Store {
  constructor() {
    this.profiles = new Map();
    this.requests = new Map();
    this.messages = new Map();
    this.nextRequest = 1;
    this.nextMessage = 1;
  }
}

function createStore() {
  return new Store();
}

function addProfile(state, ident, role, field, score, cap) {
  state.profiles.set(ident, { id: ident, role, field, score, cap });
}

function getProfile(state, ident) {
  return state.profiles.get(ident);
}

function removeProfile(state, ident) {
  state.profiles.delete(ident);
}

function addRequest(state, student, pro) {
  const rid = "r" + String(state.nextRequest);
  state.nextRequest += 1;
  state.requests.set(rid, { rid, student, pro, status: "pending" });
  return rid;
}

function getRequest(state, rid) {
  return state.requests.get(rid);
}

function findPairRequest(state, left, right) {
  for (const req of state.requests.values()) {
    if (req.student === left && req.pro === right) {
      return req;
    }
    if (req.student === right && req.pro === left) {
      return req;
    }
  }
  return undefined;
}

function acceptedFor(state, ident) {
  let count = 0;
  for (const req of state.requests.values()) {
    if (req.status === "accepted" &&
        (req.student === ident || req.pro === ident)) {
      count += 1;
    }
  }
  return count;
}

function acceptedForPro(state, proId) {
  let count = 0;
  for (const req of state.requests.values()) {
    if (req.status === "accepted" && req.pro === proId) {
      count += 1;
    }
  }
  return count;
}

function hasReference(state, ident) {
  for (const req of state.requests.values()) {
    if (req.student === ident || req.pro === ident) {
      return true;
    }
  }
  for (const msg of state.messages.values()) {
    if (msg.sender === ident || msg.receiver === ident) {
      return true;
    }
  }
  return false;
}

function addMessage(state, sender, receiver, text) {
  const seq = state.nextMessage;
  state.nextMessage += 1;
  state.messages.set(seq, { seq, sender, receiver, text });
  return seq;
}

function removeMessage(state, seq) {
  state.messages.delete(seq);
}

function acceptedPair(state, left, right) {
  for (const req of state.requests.values()) {
    if (req.status !== "accepted") {
      continue;
    }
    if (req.student === left && req.pro === right) {
      return true;
    }
    if (req.student === right && req.pro === left) {
      return true;
    }
  }
  return false;
}

module.exports = {
  Store,
  createStore,
  addProfile,
  getProfile,
  removeProfile,
  addRequest,
  getRequest,
  findPairRequest,
  acceptedFor,
  acceptedForPro,
  hasReference,
  addMessage,
  removeMessage,
  acceptedPair,
};
