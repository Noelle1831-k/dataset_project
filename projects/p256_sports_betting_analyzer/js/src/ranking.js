const ORDER = { H: 0, D: 1, A: 2 };

function prediction(match) {
  const rawHome = Math.floor(100000000 / match.hOdds);
  const rawDraw = Math.floor(100000000 / match.dOdds);
  const rawAway = Math.floor(100000000 / match.aOdds);
  const weightHome = rawHome * 2 + match.hForm * 100;
  const weightDraw = rawDraw * 3;
  const weightAway = rawAway * 2 + match.aForm * 100;
  const total = weightHome + weightDraw + weightAway;
  const pHome = Math.floor((weightHome * 10000) / total);
  const pDraw = Math.floor((weightDraw * 10000) / total);
  const pAway = 10000 - pHome - pDraw;
  return [pHome, pDraw, pAway];
}

function buildCandidates(probabilities, match) {
  const odds = { H: match.hOdds, D: match.dOdds, A: match.aOdds };
  const result = [];
  for (const outcome of ["H", "D", "A"]) {
    const prob = probabilities[ORDER[outcome]];
    const ev = Math.floor((prob * odds[outcome]) / 10000);
    result.push({ out: outcome, prob, odds: odds[outcome], ev });
  }
  return result;
}

function rankCandidates(candidates) {
  return candidates.slice().sort((left, right) => {
    if (right.ev !== left.ev) {
      return right.ev - left.ev;
    }
    if (right.prob !== left.prob) {
      return right.prob - left.prob;
    }
    return ORDER[left.out] - ORDER[right.out];
  });
}

function bestCandidate(candidates) {
  const ordered = rankCandidates(candidates);
  return ordered.length > 0 ? ordered[0] : null;
}

module.exports = { prediction, buildCandidates, rankCandidates, bestCandidate };
