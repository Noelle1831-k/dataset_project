const { compatibility } = require("./domain");
function rankMatches(registry, pid, limit) {
  const subject = registry.get(pid);
  const ranked = [];
  if (subject === null) return ranked;
  for (const other of registry.allActive()) {
    if (other.pid === pid) continue;
    const result = compatibility(subject, other);
    ranked.push({ pid: other.pid, score: result.score, shared: result.shared });
  }
  ranked.sort((a, b) => {
    if (b.score !== a.score) return b.score - a.score;
    if (b.shared !== a.shared) return b.shared - a.shared;
    if (a.pid < b.pid) return -1;
    return a.pid > b.pid ? 1 : 0;
  });
  return ranked.slice(0, limit);
}
function filterProfiles(registry, low, high, city, interest) {
  const selected = [];
  for (const profile of registry.allActive()) {
    if (profile.age < low || profile.age > high) continue;
    if (city !== null && profile.city !== city) continue;
    if (interest !== null && !profile.interests.includes(interest)) continue;
    selected.push(profile);
  }
  selected.sort((a, b) => a.age - b.age || (a.pid < b.pid ? -1 : a.pid > b.pid ? 1 : 0));
  return selected;
}
function topInterestCounts(registry, limit = 3) {
  const counts = new Map();
  for (const profile of registry.allActive()) {
    for (const interest of profile.interests) {
      counts.set(interest, (counts.get(interest) || 0) + 1);
    }
  }
  const rows = Array.from(counts.entries()).sort((a, b) => b[1] - a[1] || (a[0] < b[0] ? -1 : 1));
  return rows.slice(0, limit);
}
module.exports = { rankMatches, filterProfiles, topInterestCounts };
