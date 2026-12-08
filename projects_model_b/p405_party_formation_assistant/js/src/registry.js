// Indexed character/party repository with aggregate counters.
const { MAX_CHARS, MAX_PARTIES, MAX_MEMBERS, buildCharacter } = require("./domain");

function createRegistry() {
  const state = { chars: [], parties: [] };

  function countChars() {
    let total = 0;
    for (let i = 0; i < state.chars.length; i += 1) {
      if (state.chars[i].active) {
        total += 1;
      }
    }
    return total;
  }

  function countParties() {
    let total = 0;
    for (let i = 0; i < state.parties.length; i += 1) {
      if (state.parties[i].active) {
        total += 1;
      }
    }
    return total;
  }

  function findChar(cid) {
    for (let i = 0; i < state.chars.length; i += 1) {
      const ch = state.chars[i];
      if (ch.active && ch.cid === cid) {
        return ch;
      }
    }
    return undefined;
  }

  function findParty(pid) {
    for (let i = 0; i < state.parties.length; i += 1) {
      const party = state.parties[i];
      if (party.active && party.pid === pid) {
        return party;
      }
    }
    return undefined;
  }

  function slotFor(cid) {
    for (let i = 0; i < state.chars.length; i += 1) {
      if (state.chars[i].cid === cid) {
        return i;
      }
    }
    return -1;
  }

  function addChar(ch) {
    const slot = slotFor(ch.cid);
    if (slot >= 0) {
      state.chars[slot] = ch;
      return true;
    }
    if (state.chars.length >= MAX_CHARS) {
      return false;
    }
    state.chars.push(ch);
    return true;
  }

  function dropChar(cid) {
    const ch = findChar(cid);
    if (ch === undefined) {
      return -1;
    }
    ch.active = false;
    let touched = 0;
    for (let i = 0; i < state.parties.length; i += 1) {
      const party = state.parties[i];
      if (!party.active || !party.members.includes(cid)) {
        continue;
      }
      party.members = party.members.filter((member) => member !== cid);
      touched += 1;
      if (party.members.length === 0) {
        party.active = false;
      }
    }
    return touched;
  }

  function addParty(party) {
    if (party.members.length > MAX_MEMBERS) {
      return false;
    }
    let slot = -1;
    for (let i = 0; i < state.parties.length; i += 1) {
      if (state.parties[i].pid === party.pid) {
        slot = i;
        break;
      }
    }
    if (slot >= 0) {
      state.parties[slot] = party;
      return true;
    }
    if (state.parties.length >= MAX_PARTIES) {
      return false;
    }
    state.parties.push(party);
    return true;
  }

  function activeParties() {
    return state.parties.filter((party) => party.active);
  }

  function snapshot() {
    const chars = state.chars.map((ch) => ({ ...ch }));
    const parties = state.parties.map((party) => ({ ...party, members: party.members.slice() }));
    return { chars, parties };
  }

  function restore(snap) {
    state.chars = snap.chars;
    state.parties = snap.parties;
  }

  return {
    state, countChars, countParties, findChar, findParty, slotFor,
    addChar, dropChar, addParty, activeParties, snapshot, restore,
  };
}

module.exports = { createRegistry };
