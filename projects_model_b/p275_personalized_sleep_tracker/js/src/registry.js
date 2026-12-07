"use strict";
function createRegistry() {
  const users = Object.create(null);
  const logs = [];
  let version = 0;
  function addUser(user) { users[user.uid] = user; }
  function getUser(uid) { return users[uid] === undefined ? null : users[uid]; }
  function removeUser(uid) {
    delete users[uid];
    for (let i = logs.length - 1; i >= 0; i -= 1) {
      if (logs[i].uid === uid) logs.splice(i, 1);
    }
  }
  function addLog(entry) {
    const user = users[entry.uid];
    user.quality = entry.quality;
    user.caffeine = entry.caffeine;
    user.exercise = entry.exercise;
    user.logs += 1;
    user.lastDate = entry.date;
    logs.push(entry);
  }
  function snapshot() {
    const copy = {};
    for (const uid of Object.keys(users)) copy[uid] = { ...users[uid] };
    return { version, users: copy, logs: logs.map((entry) => ({ ...entry })) };
  }
  function restore(snap) {
    for (const uid of Object.keys(users)) delete users[uid];
    for (const uid of Object.keys(snap.users)) users[uid] = { ...snap.users[uid] };
    logs.length = 0;
    for (const entry of snap.logs) logs.push({ ...entry });
    version = snap.version;
  }
  function listUsers() { return Object.keys(users).map((uid) => users[uid]); }
  return { addUser, getUser, removeUser, addLog, snapshot, restore, listUsers,
    totalLogs: () => logs.length, getVersion: () => version,
    advance: () => { version += 1; return version; } };
}
module.exports = { createRegistry };
