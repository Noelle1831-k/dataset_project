function calculateScore(tier, enemy, skill, time) {
  const base = tier * 40;
  const power = enemy * 3;
  const craft = skill * 2;
  const urgency = 300 - time;
  return base + power + craft + urgency;
}

function gradeFor(score) {
  if (score < 1000) {
    return "Easy";
  }
  if (score < 1800) {
    return "Normal";
  }
  if (score < 2600) {
    return "Hard";
  }
  return "Epic";
}

function questScore(quest) {
  return calculateScore(quest.tier, quest.enemy, quest.skill, quest.time);
}

function sortForRanking(quests) {
  return quests.slice().sort((left, right) => {
    const scoreDelta = questScore(right) - questScore(left);
    if (scoreDelta !== 0) {
      return scoreDelta;
    }
    if (left.qid < right.qid) {
      return -1;
    }
    if (left.qid > right.qid) {
      return 1;
    }
    return 0;
  });
}

function topK(quests, limit) {
  return sortForRanking(quests).slice(0, limit);
}

function rankLines(quests, limit) {
  const ordered = topK(quests, limit);
  const lines = [`OK TOP ${ordered.length}`];
  let position = 0;
  for (const quest of ordered) {
    position += 1;
    const score = questScore(quest);
    lines.push(`RANK ${position} ${quest.qid} ${score} ${gradeFor(score)}`);
  }
  return lines.join("\n");
}

module.exports = { calculateScore, gradeFor, questScore, sortForRanking, topK, rankLines };
