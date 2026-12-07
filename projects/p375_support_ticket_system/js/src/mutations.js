"use strict";

const parser = require("./parser");
const ranking = require("./ranking");
const { Ticket } = require("./store");

function createTicket(state, args) {
  if (args.length < 4) {
    return { ok: false, text: "ERR SYNTAX" };
  }
  if (!parser.validCode(args[0], parser.MAX_ID_LEN)) {
    return { ok: false, text: "ERR ID" };
  }
  const priority = parser.parsePriority(args[1]);
  if (priority === null) {
    return { ok: false, text: "ERR PRIORITY" };
  }
  const minutes = parser.parseMinutes(args[2]);
  if (minutes === null) {
    return { ok: false, text: "ERR MINUTES" };
  }
  if (!parser.validCode(args[3], parser.MAX_AGENT_LEN)) {
    return { ok: false, text: "ERR AGENT" };
  }
  if (state.find(args[0]) !== null) {
    return { ok: false, text: "ERR DUP_ID" };
  }
  if (state.count() >= state.capacity) {
    return { ok: false, text: "ERR CAPACITY" };
  }
  const subject = parser.makeSubject(args.slice(4));
  const item = new Ticket(args[0], priority, minutes, args[3], subject);
  state.add(item);
  return { ok: true, text: "OK CREATE " + item.tid + " " + ranking.score(item) };
}

function updateTicket(state, args) {
  if (args.length !== 4) {
    return { ok: false, text: "ERR SYNTAX" };
  }
  if (!parser.validCode(args[0], parser.MAX_ID_LEN)) {
    return { ok: false, text: "ERR ID" };
  }
  const priority = parser.parsePriority(args[1]);
  if (priority === null) {
    return { ok: false, text: "ERR PRIORITY" };
  }
  const minutes = parser.parseMinutes(args[2]);
  if (minutes === null) {
    return { ok: false, text: "ERR MINUTES" };
  }
  if (!parser.validState(args[3])) {
    return { ok: false, text: "ERR STATE" };
  }
  const item = state.find(args[0]);
  if (item === null) {
    return { ok: false, text: "ERR NOT_FOUND" };
  }
  item.priority = priority;
  item.minutes = minutes;
  item.state = args[3];
  return { ok: true, text: "OK UPDATE " + item.tid + " " + ranking.score(item) };
}

function assignTicket(state, args) {
  if (args.length !== 2) {
    return { ok: false, text: "ERR SYNTAX" };
  }
  if (!parser.validCode(args[0], parser.MAX_ID_LEN)) {
    return { ok: false, text: "ERR ID" };
  }
  if (!parser.validCode(args[1], parser.MAX_AGENT_LEN)) {
    return { ok: false, text: "ERR AGENT" };
  }
  const item = state.find(args[0]);
  if (item === null) {
    return { ok: false, text: "ERR NOT_FOUND" };
  }
  item.agent = args[1];
  return { ok: true, text: "OK ASSIGN " + item.tid + " " + item.agent };
}

function escalateTicket(state, args) {
  if (args.length !== 1) {
    return { ok: false, text: "ERR SYNTAX" };
  }
  if (!parser.validCode(args[0], parser.MAX_ID_LEN)) {
    return { ok: false, text: "ERR ID" };
  }
  const item = state.find(args[0]);
  if (item === null) {
    return { ok: false, text: "ERR NOT_FOUND" };
  }
  if (item.state === "CLOSED") {
    return { ok: false, text: "ERR STATE" };
  }
  if (item.priority < 5) {
    item.priority += 1;
  }
  item.escalated += 1;
  return { ok: true, text: "OK ESCALATE " + item.tid + " " + item.priority + " " + ranking.score(item) };
}

function purgeTickets(state, args) {
  if (args.length !== 1) {
    return { ok: false, text: "ERR SYNTAX" };
  }
  if (!parser.validState(args[0])) {
    return { ok: false, text: "ERR STATE" };
  }
  const removed = state.removeState(args[0]);
  return { ok: true, text: "OK PURGE " + args[0] + " " + removed };
}

module.exports = { createTicket, updateTicket, assignTicket, escalateTicket, purgeTickets };
