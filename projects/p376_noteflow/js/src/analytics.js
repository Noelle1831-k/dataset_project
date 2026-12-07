const ranking = require("./ranking");
const store = require("./store");

function fail(code) {
  console.log(`ERR ${code}`);
}

function connectedComponents(state) {
  const seen = new Set();
  let components = 0;
  for (const origin of store.sortedIds(state)) {
    if (seen.has(origin)) {
      continue;
    }
    components += 1;
    const stack = [origin];
    seen.add(origin);
    while (stack.length > 0) {
      const current = stack.pop();
      for (const other of store.neighbors(state, current)) {
        if (!seen.has(other)) {
          seen.add(other);
          stack.push(other);
        }
      }
    }
  }
  return components;
}

function enumCounts(notes, field, size) {
  const counts = new Array(size).fill(0);
  for (const note of notes) {
    const index = note[field];
    if (index >= 0 && index < size) {
      counts[index] += 1;
    }
  }
  return counts;
}

function cmdStats(state, args) {
  if (args.length !== 0) {
    return fail("SYNTAX");
  }
  const notes = store.allNotes(state);
  const count = notes.length;
  let total = 0;
  for (const note of notes) {
    total += note.priority;
  }
  const average = count > 0 ? Math.floor(total / count) : 0;
  const priorities = notes.map((note) => note.priority).sort((a, b) => a - b);
  const median = count > 0 ? priorities[Math.floor((count - 1) / 2)] : 0;
  const pairs = notes.map((note) => [note.id, store.degree(state, note.id)]);
  const [hubId, hubDegree] = ranking.pickHub(pairs);
  const templates = enumCounts(notes, "template", 3);
  const colors = enumCounts(notes, "color", 5);
  const fonts = enumCounts(notes, "font", 3);
  console.log("STATS");
  console.log(`NOTES ${count}`);
  console.log(`LINKS ${store.edgeCount(state)}`);
  console.log(`AVGPRI ${average}`);
  console.log(`MEDIAN ${median}`);
  console.log(`HUB ${hubId} ${hubDegree}`);
  console.log(`COMPONENTS ${connectedComponents(state)}`);
  console.log(`TEMPLATES ${templates.join(" ")}`);
  console.log(`COLORS ${colors.join(" ")}`);
  console.log(`FONTS ${fonts.join(" ")}`);
}

module.exports = { fail, connectedComponents, enumCounts, cmdStats };
