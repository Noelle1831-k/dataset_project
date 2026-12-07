"use strict";

function compareText(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function createRegistry() {
  const profiles = new Map();
  const entries = new Map();
  const entryKey = (user, book) => `${user}\u0000${book}`;

  function getProfile(user) {
    return profiles.get(user);
  }

  function putProfile(profile) {
    profiles.set(profile.user, profile);
  }

  function removeProfile(user) {
    profiles.delete(user);
  }

  function getEntry(user, book) {
    return entries.get(entryKey(user, book));
  }

  function putEntry(entry) {
    entries.set(entryKey(entry.user, entry.book), entry);
  }

  function removeEntry(user, book) {
    entries.delete(entryKey(user, book));
  }

  function entriesFor(user) {
    const rows = [];
    for (const entry of entries.values()) {
      if (entry.user === user) rows.push(entry);
    }
    rows.sort((left, right) => compareText(left.book, right.book));
    return rows;
  }

  function allProfiles() {
    const rows = Array.from(profiles.values());
    rows.sort((left, right) => compareText(left.user, right.user));
    return rows;
  }

  function counts() {
    let read = 0;
    let reading = 0;
    let want = 0;
    for (const entry of entries.values()) {
      if (entry.status === 2) read += 1;
      else if (entry.status === 1) reading += 1;
      else want += 1;
    }
    return { profiles: profiles.size, books: entries.size, read, reading, want };
  }

  return {
    getProfile,
    putProfile,
    removeProfile,
    getEntry,
    putEntry,
    removeEntry,
    entriesFor,
    allProfiles,
    counts,
  };
}

module.exports = { createRegistry };
