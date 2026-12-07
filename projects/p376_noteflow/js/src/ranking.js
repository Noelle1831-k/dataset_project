function flowScore(note, nodeDegree) {
  const priority = note.priority;
  return priority * 3 + nodeDegree * 5;
}

function compareFlow(left, right) {
  if (left.depth !== right.depth) {
    return left.depth - right.depth;
  }
  if (left.score !== right.score) {
    return right.score - left.score;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function sortFlow(items) {
  items.sort(compareFlow);
}

function pickHub(pairs) {
  let bestId = "-";
  let bestDegree = 0;
  let haveBest = false;
  for (const [noteId, nodeDegree] of pairs) {
    if (!haveBest || nodeDegree > bestDegree) {
      bestId = noteId;
      bestDegree = nodeDegree;
      haveBest = true;
    } else if (nodeDegree === bestDegree && noteId < bestId) {
      bestId = noteId;
    }
  }
  return [bestId, bestDegree];
}

function sortIds(ids) {
  return ids.slice().sort();
}

module.exports = { flowScore, compareFlow, sortFlow, pickHub, sortIds };
