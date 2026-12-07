const { buildProfile, STATUS_ACTIVE } = require("./domain");
const { replayEntry } = require("./journal");
function createEngine(registry, journal) {
  function register(pid, age, city, interests) {
    if (registry.get(pid) !== null) return { status: "DUPLICATE", value: null };
    let profile;
    try { profile = buildProfile(pid, age, city, interests); }
    catch (error) { return { status: "BAD_ARG", value: null }; }
    registry.add(profile);
    journal.record("REGISTER", pid, null);
    return { status: "OK", value: pid };
  }
  function update(pid, age, city, interests) {
    const current = registry.get(pid);
    if (current === null) return { status: "NOT_FOUND", value: null };
    let profile;
    try { profile = buildProfile(pid, age, city, interests); }
    catch (error) { return { status: "BAD_ARG", value: null }; }
    journal.record("UPDATE", pid, current);
    registry.replace(profile);
    return { status: "OK", value: pid };
  }
  function remove(pid) {
    const current = registry.get(pid);
    if (current === null || current.status !== STATUS_ACTIVE) return { status: "NOT_FOUND", value: null };
    journal.record("REMOVE", pid, current);
    registry.remove(pid);
    return { status: "OK", value: pid };
  }
  function rollback(steps) {
    if (steps > journal.depth()) return { status: "EMPTY", value: null };
    for (let index = 0; index < steps; index += 1) {
      const entry = journal.pop();
      if (entry !== null) replayEntry(entry, registry);
    }
    return { status: "OK", value: [steps, journal.depth()] };
  }
  return { register, update, remove, rollback };
}
module.exports = { createEngine };
