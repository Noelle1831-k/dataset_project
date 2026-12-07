"use strict";

const { parseStatus } = require("./parser");
const store = require("./store");

function compareId(left, right) {
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function sortedGuests(event) {
  const items = store.guestList(event);
  items.sort(compareId);
  return items;
}

function guestRow(guest) {
  return guest.id + " " + guest.tier + " " + guest.status + " " + guest.party + " " + guest.ts;
}

function collectRows(event, wanted) {
  const rows = [];
  const guests = sortedGuests(event);
  for (let i = 0; i < guests.length; i += 1) {
    const guest = guests[i];
    if (wanted !== null && guest.status !== wanted) {
      continue;
    }
    rows.push(guestRow(guest));
  }
  return rows;
}

function handleList(state, parts) {
  if (parts.length !== 2 && parts.length !== 3) {
    return ["ERR ARITY"];
  }
  const eid = parts[1];
  const event = store.findEvent(state, eid);
  if (event === null) {
    return ["ERR NO_EVENT"];
  }
  let wanted = null;
  if (parts.length === 3) {
    wanted = parseStatus(parts[2], true);
    if (wanted === null) {
      return ["ERR BAD_STATUS"];
    }
  }
  const rows = collectRows(event, wanted);
  const lines = ["LIST " + eid + " " + rows.length];
  for (let i = 0; i < rows.length; i += 1) {
    lines.push(rows[i]);
  }
  return lines;
}

module.exports = { sortedGuests, guestRow, collectRows, handleList, compareId };
