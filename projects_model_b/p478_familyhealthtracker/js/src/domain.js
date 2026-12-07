"use strict";

const ROLE_ADULT = 0;
const ROLE_CHILD = 1;
const ROLE_SENIOR = 2;
const ROLE_NAMES = ["adult", "child", "senior"];
const ROLE_CODES = { adult: ROLE_ADULT, child: ROLE_CHILD, senior: ROLE_SENIOR };
const METRIC_NAMES = ["weight", "height", "bp_sys", "bp_dia", "steps"];

function roleFromText(text) {
  const code = ROLE_CODES[text];
  return code === undefined ? undefined : code;
}

function roleName(code) {
  if (code < 0 || code >= ROLE_NAMES.length) {
    return "unknown";
  }
  return ROLE_NAMES[code];
}

function buildMember(memberId, name, age, role, weight10, heightCm, goal) {
  return {
    id: memberId,
    name,
    age,
    role,
    weight10,
    heightCm,
    goal,
    bpSys: null,
    bpDia: null,
    steps: null,
    logs: 0,
  };
}

function buildAppointment(seq, memberId, kind, day, title) {
  return { seq, memberId, kind, day, title };
}

function profileIsValid(member) {
  if (!member || !member.id || !member.name) {
    return false;
  }
  if (member.age < 0 || member.age > 120) {
    return false;
  }
  if (![0, 1, 2].includes(member.role)) {
    return false;
  }
  if (member.weight10 < 100 || member.weight10 > 5000) {
    return false;
  }
  if (member.heightCm < 30 || member.heightCm > 250) {
    return false;
  }
  if (member.goal < 0 || member.goal > 50000) {
    return false;
  }
  return member.logs >= 0;
}

module.exports = {
  ROLE_ADULT,
  ROLE_CHILD,
  ROLE_SENIOR,
  ROLE_NAMES,
  ROLE_CODES,
  METRIC_NAMES,
  roleFromText,
  roleName,
  buildMember,
  buildAppointment,
  profileIsValid,
};
