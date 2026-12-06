// Filtering, ordering and listing predicates over the lesion store.
const { tierOf, parseInteger } = require("./parser");

function orderedLesions(lesions) {
  return lesions.slice().sort((a, b) => {
    if (a.sevBp !== b.sevBp) {
      return b.sevBp - a.sevBp;
    }
    if (a.lid < b.lid) {
      return -1;
    } else if (a.lid > b.lid) {
      return 1;
    }
    return 0;
  });
}

function cmdQuery(store, args) {
  if (args.length !== 1) {
    return "ERR ARG";
  }
  const sid = args[0];
  if (!store.hasStudy(sid)) {
    return "ERR NO_STUDY";
  }
  const lesions = store.lesionsOf(sid);
  if (lesions.length === 0) {
    return "QUERY " + sid + " EMPTY";
  }
  const lines = [];
  const ordered = orderedLesions(lesions);
  for (let i = 0; i < ordered.length; i++) {
    const lesion = ordered[i];
    lines.push("LESION " + lesion.lid + " " + lesion.sevBp + " " + tierOf(lesion.sevBp));
  }
  return lines.join("\n");
}

function filterMinSeverity(lesions, floorBp) {
  const out = [];
  for (let i = 0; i < lesions.length; i++) {
    if (lesions[i].sevBp < floorBp) {
      continue;
    }
    out.push(lesions[i]);
  }
  return out;
}

function matchField(lesion, field, value) {
  if (field === "area") {
    return lesion.area === value;
  }
  if (field === "contrast") {
    return lesion.contrast === value;
  }
  if (field === "margin") {
    return lesion.margin === value;
  }
  if (field === "count") {
    return lesion.count === value;
  }
  return false;
}

function scan(store, field, value) {
  const hits = [];
  const keys = Object.keys(store.lesions).sort();
  for (let i = 0; i < keys.length; i++) {
    if (matchField(store.lesions[keys[i]], field, value)) {
      hits.push(store.lesions[keys[i]]);
    }
  }
  return hits;
}

function regionCount(store, region) {
  let total = 0;
  for (let i = 0; i < store.order.length; i++) {
    const study = store.studies[store.order[i]];
    if (study === undefined) {
      continue;
    }
    if (study.region === region) {
      total += 1;
    }
  }
  return total;
}

function parseRankArgs(args) {
  if (args.length !== 1) {
    return null;
  }
  const k = parseInteger(args[0]);
  if (k === null || k < 1) {
    return null;
  }
  return k;
}

module.exports = {
  orderedLesions, cmdQuery, filterMinSeverity, matchField, scan, regionCount, parseRankArgs,
};
