"use strict";

const parser = require("./parser");
const store = require("./store");
const journalModule = require("./history");

const ERR_ARGS = "ERR ARGS";

function addProfile(state, journal, args) {
  if (args.length !== 5) {
    return ERR_ARGS;
  }
  const [ident, role, field, scoreTok, capTok] = args;
  if (!parser.isIdent(ident)) {
    return "ERR ID";
  }
  if (!parser.isRole(role)) {
    return "ERR ROLE";
  }
  if (!parser.isField(field)) {
    return "ERR FIELD";
  }
  const score = parser.inRange(scoreTok, 0, 100);
  if (score === null) {
    return "ERR SCORE";
  }
  const cap = parser.inRange(capTok, 0, 10);
  if (cap === null) {
    return "ERR CAP";
  }
  if (role !== "pro" && cap !== 0) {
    return "ERR CAP";
  }
  if (store.getProfile(state, ident) !== undefined) {
    return "ERR EXISTS";
  }
  store.addProfile(state, ident, role, field, score, cap);
  journalModule.recordAddProfile(journal, ident);
  return "OK PROFILE " + ident;
}

function updateProfile(state, journal, args) {
  if (args.length !== 4) {
    return ERR_ARGS;
  }
  const [ident, field, scoreTok, capTok] = args;
  if (!parser.isIdent(ident)) {
    return "ERR ID";
  }
  if (!parser.isField(field)) {
    return "ERR FIELD";
  }
  const score = parser.inRange(scoreTok, 0, 100);
  if (score === null) {
    return "ERR SCORE";
  }
  const cap = parser.inRange(capTok, 0, 10);
  if (cap === null) {
    return "ERR CAP";
  }
  const profile = store.getProfile(state, ident);
  if (profile === undefined) {
    return "ERR NOUSER";
  }
  if (profile.role !== "pro" && cap !== 0) {
    return "ERR CAP";
  }
  const accepted = store.acceptedForPro(state, ident);
  if (profile.role === "pro" && cap < accepted) {
    return "ERR CAPACITY";
  }
  const old = { field: profile.field, score: profile.score, cap: profile.cap };
  journalModule.recordUpdateProfile(journal, ident, old);
  profile.field = field;
  profile.score = score;
  profile.cap = cap;
  return "OK PROFILE " + ident;
}

function deleteProfile(state, journal, args) {
  if (args.length !== 1) {
    return ERR_ARGS;
  }
  const ident = args[0];
  if (!parser.isIdent(ident)) {
    return "ERR ID";
  }
  const profile = store.getProfile(state, ident);
  if (profile === undefined) {
    return "ERR NOUSER";
  }
  if (store.hasReference(state, ident)) {
    return "ERR BUSY";
  }
  journalModule.recordDeleteProfile(journal, profile);
  store.removeProfile(state, ident);
  return "OK PROFILE " + ident;
}

function newRequest(state, journal, args) {
  if (args.length !== 2) {
    return ERR_ARGS;
  }
  const [student, pro] = args;
  if (!parser.isIdent(student) || !parser.isIdent(pro)) {
    return "ERR ID";
  }
  const studentProfile = store.getProfile(state, student);
  const proProfile = store.getProfile(state, pro);
  if (studentProfile === undefined || proProfile === undefined) {
    return "ERR NOUSER";
  }
  if (!["student", "grad"].includes(studentProfile.role)) {
    return "ERR ROLE";
  }
  if (proProfile.role !== "pro") {
    return "ERR ROLE";
  }
  if (student === pro) {
    return "ERR SELF";
  }
  if (store.findPairRequest(state, student, pro) !== undefined) {
    return "ERR DUPREQ";
  }
  const rid = store.addRequest(state, student, pro);
  journalModule.recordNewRequest(journal, rid);
  return "OK REQUEST " + rid;
}

function respondRequest(state, journal, args) {
  if (args.length !== 2) {
    return ERR_ARGS;
  }
  const [rid, action] = args;
  if (!parser.isIdent(rid)) {
    return "ERR ID";
  }
  if (action !== "accept" && action !== "decline") {
    return ERR_ARGS;
  }
  const req = store.getRequest(state, rid);
  if (req === undefined) {
    return "ERR NOREQ";
  }
  if (req.status !== "pending") {
    return "ERR REQSTATE";
  }
  if (action === "accept") {
    const cap = store.getProfile(state, req.pro).cap;
    if (store.acceptedForPro(state, req.pro) >= cap) {
      return "ERR CAPACITY";
    }
    req.status = "accepted";
    journalModule.recordResponse(journal, rid);
    return "OK REQUEST " + rid + " ACCEPTED";
  }
  req.status = "declined";
  journalModule.recordResponse(journal, rid);
  return "OK REQUEST " + rid + " DECLINED";
}

function sendMessage(state, journal, args) {
  if (args.length < 2) {
    return ERR_ARGS;
  }
  const sender = args[0];
  const receiver = args[1];
  if (!parser.isIdent(sender) || !parser.isIdent(receiver)) {
    return "ERR ID";
  }
  if (store.getProfile(state, sender) === undefined) {
    return "ERR NOUSER";
  }
  if (store.getProfile(state, receiver) === undefined) {
    return "ERR NOUSER";
  }
  if (sender === receiver) {
    return "ERR SELF";
  }
  if (!store.acceptedPair(state, sender, receiver)) {
    return "ERR NOTCONNECTED";
  }
  const text = parser.normalizeText(args.slice(2));
  if (text === null) {
    return "ERR TEXT";
  }
  const seq = store.addMessage(state, sender, receiver, text);
  journalModule.recordMessage(journal, seq);
  return "OK MSG m" + String(seq);
}

module.exports = {
  addProfile,
  updateProfile,
  deleteProfile,
  newRequest,
  respondRequest,
  sendMessage,
};
