"use strict";

const { alertsFor, gradeFor, lesionPoints, statusOf, studyScore } = require("./domain");

function findingLine(number, lesion) {
  return (
    `FINDING n=${number} type=${lesion.kind} size=${lesion.size} ` +
    `confidence=${lesion.confidence} points=${lesionPoints(lesion)}`
  );
}

function inspectLines(study) {
  const score = studyScore(study);
  const lines = [
    `OK INSPECT id=${study.ident} modality=${study.modality} region=${study.region} ` +
      `quality=${study.quality} status=${statusOf(study)} lesions=${study.lesions.length} ` +
      `score=${score} grade=${gradeFor(score)} alerts=${alertsFor(study)}`,
  ];
  study.lesions.forEach((lesion, index) => {
    lines.push(findingLine(index + 1, lesion));
  });
  return lines;
}

function reportLines(study) {
  const score = studyScore(study);
  const lines = [
    `BEGIN_REPORT id=${study.ident} modality=${study.modality} region=${study.region} ` +
      `quality=${study.quality}`,
  ];
  study.lesions.forEach((lesion, index) => {
    lines.push(findingLine(index + 1, lesion));
  });
  lines.push(
    `SUMMARY lesions=${study.lesions.length} score=${score} ` +
      `grade=${gradeFor(score)} alerts=${alertsFor(study)}`
  );
  lines.push(`END_REPORT id=${study.ident} status=${statusOf(study)}`);
  return lines;
}

module.exports = { findingLine, inspectLines, reportLines };
