"use strict";

const cloneProfile = (row) => ({ ...row });
const cloneRequest = (row) => ({ ...row });
const compareText = (left, right) => (left < right ? -1 : left > right ? 1 : 0);

function createRegistry() {
  const users = {};
  const requests = {};

  function addUser(profile) {
    users[profile.id] = profile;
  }

  function getUser(uid) {
    return Object.prototype.hasOwnProperty.call(users, uid) ? users[uid] : undefined;
  }

  function replaceUser(profile) {
    users[profile.id] = profile;
  }

  function removeUser(uid) {
    let dropped = 0;
    for (const rid of Object.keys(requests).sort(compareText)) {
      const item = requests[rid];
      if (item.mentor === uid || item.mentee === uid) {
        delete requests[rid];
        dropped += 1;
      }
    }
    delete users[uid];
    return dropped;
  }

  function addRequest(request) {
    requests[request.rid] = request;
  }

  function getRequest(rid) {
    return Object.prototype.hasOwnProperty.call(requests, rid) ? requests[rid] : undefined;
  }

  function pairRequest(mentor, mentee) {
    for (const rid of Object.keys(requests).sort(compareText)) {
      const item = requests[rid];
      if (item.mentor === mentor && item.mentee === mentee &&
          (item.status === "pending" || item.status === "accepted")) {
        return item;
      }
    }
    return undefined;
  }

  function statusCount(status) {
    return Object.values(requests).filter((item) => item.status === status).length;
  }

  function acceptedFor(uid) {
    return Object.values(requests).filter(
      (item) => item.mentor === uid && item.status === "accepted"
    ).length;
  }

  function declinedFor(uid) {
    return Object.values(requests).filter(
      (item) => item.mentor === uid && item.status === "declined"
    ).length;
  }

  function nextRequestId() {
    let highest = 0;
    for (const rid of Object.keys(requests)) {
      const match = /^R(\d+)$/.exec(rid);
      if (match !== null && parseInt(match[1], 10) > highest) {
        highest = parseInt(match[1], 10);
      }
    }
    return `R${highest + 1}`;
  }

  function snapshot() {
    const userRows = Object.keys(users).sort(compareText).map((key) => cloneProfile(users[key]));
    const requestRows = Object.keys(requests).sort(compareText).map((key) => cloneRequest(requests[key]));
    return { users: userRows, requests: requestRows };
  }

  function restore(snap) {
    for (const key of Object.keys(users)) delete users[key];
    for (const key of Object.keys(requests)) delete requests[key];
    snap.users.forEach((row) => { users[row.id] = cloneProfile(row); });
    snap.requests.forEach((row) => { requests[row.rid] = cloneRequest(row); });
  }

  return {
    users, requests, addUser, getUser, replaceUser, removeUser, addRequest,
    getRequest, pairRequest, statusCount, acceptedFor, declinedFor, nextRequestId,
    snapshot, restore,
  };
}

module.exports = { createRegistry, cloneProfile, cloneRequest, compareText };
