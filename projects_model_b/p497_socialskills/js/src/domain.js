// Learner entity construction and deterministic mutation guards.
const { parseWord, parseSkill, parseTrack } = require("./lexer");

const MAX_SCORE = 1000;
const MAX_PRACTICE = 100;

function createMember(memberId, name, track) {
  return { id: memberId, name, track, skills: [0, 0, 0, 0], goals: [0, 0, 0, 0], sessions: 0 };
}

function cloneMember(member) {
  return {
    id: member.id,
    name: member.name,
    track: member.track,
    skills: member.skills.slice(),
    goals: member.goals.slice(),
    sessions: member.sessions,
  };
}

function canonicalSkill(token) {
  return parseSkill(token);
}

function skillIndex(skill) {
  return ["COMMUNICATION", "EMPATHY", "LISTENING", "RESILIENCE"].indexOf(skill);
}

function buildMember(memberId, name, track) {
  const validId = parseWord(memberId);
  const validName = parseWord(name);
  const validTrack = parseTrack(track);
  if (validId === null || validName === null || validTrack === null) return null;
  return createMember(validId, validName, validTrack);
}

function scoreTotal(member) {
  let total = 0;
  for (let index = 0; index < member.skills.length; index += 1) total += member.skills[index];
  return total;
}

function practiceAllowed(member, index, points) {
  return points >= 0 && points <= MAX_PRACTICE && member.skills[index] + points <= MAX_SCORE;
}

function goalAllowed(target) {
  return Number.isSafeInteger(target) && target >= 0 && target <= MAX_SCORE;
}

function goalAchieved(member, index) {
  return member.goals[index] > 0 && member.skills[index] >= member.goals[index];
}

module.exports = { MAX_SCORE, MAX_PRACTICE, createMember, cloneMember, canonicalSkill, skillIndex, buildMember, scoreTotal, practiceAllowed, goalAllowed, goalAchieved };
