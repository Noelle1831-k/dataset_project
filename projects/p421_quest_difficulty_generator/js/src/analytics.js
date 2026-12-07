const { questScore, gradeFor } = require("./ranking");

function collectScores(store) {
  const scores = [];
  for (const quest of store.values()) {
    scores.push(questScore(quest));
  }
  return scores;
}

function medianOf(sortedScores) {
  const count = sortedScores.length;
  if (count === 0) {
    return 0;
  }
  const middle = Math.floor(count / 2);
  if (count % 2 === 1) {
    return sortedScores[middle];
  }
  return Math.floor((sortedScores[middle - 1] + sortedScores[middle]) / 2);
}

function statsReport(store) {
  const quests = store.values();
  const count = quests.length;
  const scores = collectScores(store);
  scores.sort((left, right) => left - right);
  let total = 0;
  for (const score of scores) {
    total += score;
  }
  const average = count > 0 ? Math.floor(total / count) : 0;
  const median = medianOf(scores);
  const minimum = count > 0 ? scores[0] : 0;
  const maximum = count > 0 ? scores[count - 1] : 0;
  let easy = 0;
  let normal = 0;
  let hard = 0;
  let epic = 0;
  for (const quest of quests) {
    const grade = gradeFor(questScore(quest));
    if (grade === "Easy") {
      easy += 1;
    } else if (grade === "Normal") {
      normal += 1;
    } else if (grade === "Hard") {
      hard += 1;
    } else {
      epic += 1;
    }
  }
  return `OK STATS count=${count} total=${total} avg=${average} median=${median} min=${minimum} max=${maximum} easy=${easy} normal=${normal} hard=${hard} epic=${epic}`;
}

module.exports = { collectScores, medianOf, statsReport };
