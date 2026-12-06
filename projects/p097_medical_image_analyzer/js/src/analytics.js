// Aggregate statistics, report formatting and integer-safe measures.
const { tierOf } = require("./parser");
const { worstTier } = require("./ranking");

function meanBp(lesions) {
  if (lesions.length === 0) {
    return 0;
  }
  let total = 0;
  for (let i = 0; i < lesions.length; i++) {
    total += lesions[i].sevBp;
  }
  return Math.floor(total / lesions.length);
}

function medianBp(lesions) {
  if (lesions.length === 0) {
    return 0;
  }
  const values = lesions.map((lesion) => lesion.sevBp).sort((a, b) => a - b);
  const mid = Math.floor(values.length / 2);
  if (values.length % 2 === 1) {
    return values[mid];
  }
  return Math.floor((values[mid - 1] + values[mid]) / 2);
}

function countCritical(lesions) {
  let total = 0;
  for (let i = 0; i < lesions.length; i++) {
    if (lesions[i].sevBp >= 8000) {
      total += 1;
    }
  }
  return total;
}

function countMalignant(lesions) {
  let total = 0;
  for (let i = 0; i < lesions.length; i++) {
    if (lesions[i].malignant === 1) {
      total += 1;
    }
  }
  return total;
}

function extremes(lesions) {
  if (lesions.length === 0) {
    return [0, 0];
  }
  let high = lesions[0].sevBp;
  let low = lesions[0].sevBp;
  for (let i = 1; i < lesions.length; i++) {
    if (lesions[i].sevBp > high) {
      high = lesions[i].sevBp;
    }
    if (lesions[i].sevBp < low) {
      low = lesions[i].sevBp;
    }
  }
  return [high, low];
}

function topRegion(store) {
  const counts = {};
  for (let i = 0; i < store.order.length; i++) {
    const study = store.studies[store.order[i]];
    if (study === undefined) {
      continue;
    }
    const region = study.region;
    counts[region] = (counts[region] || 0) + 1;
  }
  const regions = Object.keys(counts).sort();
  if (regions.length === 0) {
    return ["NONE", 0];
  }
  let best = "NONE";
  let bestN = -1;
  for (let i = 0; i < regions.length; i++) {
    const n = counts[regions[i]];
    if (n > bestN) {
      best = regions[i];
      bestN = n;
    }
  }
  return [best, bestN];
}

function cmdStats(store) {
  const lesions = store.allLesions();
  const span = extremes(lesions);
  const region = topRegion(store);
  const parts = [
    "STUDIES " + store.order.length,
    "LESIONS " + lesions.length,
    "CRITICAL " + countCritical(lesions),
    "MALIGNANT " + countMalignant(lesions),
    "MEAN_SEV " + meanBp(lesions),
    "MEDIAN_SEV " + medianBp(lesions),
    "MAX_SEV " + span[0],
    "MIN_SEV " + span[1],
    "TOP_REGION " + region[0] + " " + region[1],
  ];
  return parts.join("\n");
}

function cmdReport(store, args) {
  if (args.length !== 1) {
    return "ERR ARG";
  }
  const sid = args[0];
  const study = store.studies[sid];
  if (study === undefined) {
    return "ERR NO_STUDY";
  }
  const lesions = store.lesionsOf(sid);
  const span = extremes(lesions);
  const lines = [
    "REPORT " + sid + " " + study.modality + " " + study.region,
    "  LEGIONS " + lesions.length,
    "  CRITICAL " + countCritical(lesions),
    "  MALIGNANT " + countMalignant(lesions),
    "  MEAN " + meanBp(lesions),
    "  MAX " + span[0],
    "  RISK " + worstTier(lesions),
  ];
  return lines.join("\n");
}

module.exports = {
  meanBp, medianBp, countCritical, countMalignant, extremes, topRegion, cmdStats, cmdReport,
};
