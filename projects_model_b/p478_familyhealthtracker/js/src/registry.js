"use strict";

const { buildAppointment, buildMember } = require("./domain");
const MAX_MEMBERS = 256;

function createRegistry() {
  let members = new Map();
  let appointments = [];
  let nextAppointment = 1;

  function addMember(member) {
    if (members.has(member.id) || members.size >= MAX_MEMBERS) {
      return false;
    }
    members.set(member.id, member);
    return true;
  }

  function getMember(memberId) {
    return members.get(memberId);
  }

  function removeMember(memberId) {
    if (!members.has(memberId)) {
      return false;
    }
    members.delete(memberId);
    appointments = appointments.filter((row) => row.memberId !== memberId);
    return true;
  }

  function orderedMembers() {
    const keys = Array.from(members.keys()).sort();
    return keys.map((key) => members.get(key));
  }

  function schedule(memberId, kind, day, title) {
    const row = buildAppointment(nextAppointment, memberId, kind, day, title);
    nextAppointment += 1;
    appointments.push(row);
    return row;
  }

  function appointmentsFor(memberId) {
    return appointments
      .filter((row) => row.memberId === memberId)
      .sort((left, right) => left.day - right.day || left.seq - right.seq);
  }

  function snapshot() {
    const copy = new Map();
    for (const [key, member] of members) {
      copy.set(key, buildMember(member.id, member.name, member.age, member.role,
        member.weight10, member.heightCm, member.goal));
      const saved = copy.get(key);
      saved.bpSys = member.bpSys;
      saved.bpDia = member.bpDia;
      saved.steps = member.steps;
      saved.logs = member.logs;
    }
    const rows = appointments.map((row) =>
      buildAppointment(row.seq, row.memberId, row.kind, row.day, row.title));
    return { members: copy, appointments: rows, nextAppointment };
  }

  function restore(saved) {
    members = new Map(saved.members);
    appointments = saved.appointments.map((row) =>
      buildAppointment(row.seq, row.memberId, row.kind, row.day, row.title));
    nextAppointment = saved.nextAppointment;
  }

  return {
    addMember,
    getMember,
    removeMember,
    orderedMembers,
    schedule,
    appointmentsFor,
    snapshot,
    restore,
    memberCount: () => members.size,
  };
}

module.exports = { MAX_MEMBERS, createRegistry };
