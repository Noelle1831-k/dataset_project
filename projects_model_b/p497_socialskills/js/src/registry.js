// Primary-keyed repository with detachable journal snapshots.
const { cloneMember, scoreTotal } = require("./domain");

function createRegistry() {
  const members = new Map();

  function add(member) {
    if (members.has(member.id)) return false;
    members.set(member.id, member);
    return true;
  }

  function get(memberId) {
    return members.get(memberId);
  }

  function size() {
    return members.size;
  }

  function values() {
    return Array.from(members.values());
  }

  function snapshot() {
    const copy = new Map();
    for (const [memberId, member] of members) copy.set(memberId, cloneMember(member));
    return copy;
  }

  function restore(frame) {
    members.clear();
    for (const [memberId, member] of frame) members.set(memberId, cloneMember(member));
  }

  function totals() {
    let sessions = 0;
    let points = 0;
    for (const member of members.values()) {
      sessions += member.sessions;
      points += scoreTotal(member);
    }
    return { sessions, points };
  }

  return { add, get, size, values, snapshot, restore, totals };
}

module.exports = { createRegistry };
