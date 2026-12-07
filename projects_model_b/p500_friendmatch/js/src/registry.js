const { cloneProfile, STATUS_ACTIVE } = require("./domain");
function compareIds(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}
function createRegistry() {
  const profiles = new Map();
  function add(profile) {
    if (profiles.has(profile.pid)) return false;
    profiles.set(profile.pid, profile);
    return true;
  }
  function get(pid) {
    const value = profiles.get(pid);
    return value === undefined ? null : value;
  }
  function replace(profile) {
    profiles.set(profile.pid, profile);
  }
  function remove(pid) {
    if (!profiles.has(pid)) return false;
    profiles.delete(pid);
    return true;
  }
  function allActive() {
    const values = Array.from(profiles.values()).filter((p) => p.status === STATUS_ACTIVE);
    values.sort((a, b) => compareIds(a.pid, b.pid));
    return values;
  }
  function count() { return profiles.size; }
  function activeCount() { return allActive().length; }
  function distinctCities() {
    return new Set(allActive().map((profile) => profile.city)).size;
  }
  function snapshot(pid) { return cloneProfile(get(pid)); }
  return { add, get, replace, remove, allActive, count, activeCount, distinctCities, snapshot };
}
module.exports = { createRegistry, compareIds };
