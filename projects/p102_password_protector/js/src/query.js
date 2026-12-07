"use strict";

function countSamePassword(vault, target) {
  let matches = 0;
  const entries = vault.allEntries();
  for (let i = 0; i < entries.length; i += 1) {
    if (entries[i].password === target.password) {
      matches += 1;
    }
  }
  return matches;
}

function riskFlags(vault, entry) {
  let flags = "";
  if (entry.score < 50) {
    flags += "W";
  }
  if (countSamePassword(vault, entry) > 1) {
    flags += "R";
  }
  return flags.length > 0 ? flags : "-";
}

function showAccount(vault, id) {
  const entry = vault.get(id);
  if (entry === undefined) {
    return "ERR NOT_FOUND";
  }
  const flags = riskFlags(vault, entry);
  return `ACCOUNT ${entry.id} ${entry.service} ${entry.username} ******** ${entry.score} ${flags}`;
}

function matches(entry, minScore, prefix) {
  if (entry.score < minScore) {
    return false;
  }
  if (prefix !== null && !entry.service.startsWith(prefix)) {
    return false;
  }
  return true;
}

function listAccounts(vault, minScore, prefix) {
  const selected = vault.allEntries().filter((entry) => matches(entry, minScore, prefix));
  const lines = [`LIST ${selected.length}`];
  selected.forEach((entry) => {
    const flags = riskFlags(vault, entry);
    lines.push(`ITEM ${entry.id} ${entry.service} ${entry.username} ${entry.score} ${flags}`);
  });
  return lines;
}

module.exports = { countSamePassword, riskFlags, showAccount, matches, listAccounts };
