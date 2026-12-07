#include "common.h"

void reg_init(Registry *registry)
{
    memset(registry, 0, sizeof(*registry));
    registry->next_appointment = 1;
}

Member *reg_find(Registry *registry, const char *id)
{
    for (int i = 0; i < registry->member_count; i++) {
        if (strcmp(registry->members[i].id, id) == 0) {
            return &registry->members[i];
        }
    }
    return NULL;
}

bool reg_add(Registry *registry, const Member *member)
{
    if (reg_find(registry, member->id) != NULL ||
        registry->member_count >= MAX_MEMBERS) {
        return false;
    }
    registry->members[registry->member_count] = *member;
    registry->member_count++;
    return true;
}

bool reg_remove(Registry *registry, const char *id)
{
    int found = -1;
    for (int i = 0; i < registry->member_count; i++) {
        if (strcmp(registry->members[i].id, id) == 0) {
            found = i;
            break;
        }
    }
    if (found < 0) {
        return false;
    }
    for (int i = found; i + 1 < registry->member_count; i++) {
        registry->members[i] = registry->members[i + 1];
    }
    registry->member_count--;
    int write_at = 0;
    for (int i = 0; i < registry->appointment_count; i++) {
        if (strcmp(registry->appointments[i].member_id, id) != 0) {
            registry->appointments[write_at++] = registry->appointments[i];
        }
    }
    registry->appointment_count = write_at;
    return true;
}

int reg_copy_members(const Registry *registry, Member *out, int capacity)
{
    int count = registry->member_count < capacity ? registry->member_count : capacity;
    for (int i = 0; i < count; i++) {
        out[i] = registry->members[i];
    }
    for (int i = 0; i < count; i++) {
        for (int j = i + 1; j < count; j++) {
            if (strcmp(out[j].id, out[i].id) < 0) {
                Member swap = out[i];
                out[i] = out[j];
                out[j] = swap;
            }
        }
    }
    return count;
}

int reg_appointments_for(const Registry *registry, const char *member_id,
                         Appointment *out, int capacity)
{
    int count = 0;
    for (int i = 0; i < registry->appointment_count; i++) {
        if (strcmp(registry->appointments[i].member_id, member_id) == 0 &&
            count < capacity) {
            out[count++] = registry->appointments[i];
        }
    }
    for (int i = 0; i < count; i++) {
        for (int j = i + 1; j < count; j++) {
            if (out[j].day < out[i].day ||
                (out[j].day == out[i].day && out[j].seq < out[i].seq)) {
                Appointment swap = out[i];
                out[i] = out[j];
                out[j] = swap;
            }
        }
    }
    return count;
}

Appointment reg_schedule(Registry *registry, const char *member_id,
                         const char *kind, int day, const char *title)
{
    Appointment row;
    memset(&row, 0, sizeof(row));
    row.seq = registry->next_appointment++;
    strncpy(row.member_id, member_id, sizeof(row.member_id) - 1);
    strncpy(row.kind, kind, sizeof(row.kind) - 1);
    row.day = day;
    strncpy(row.title, title, sizeof(row.title) - 1);
    if (registry->appointment_count < MAX_APPOINTMENTS) {
        registry->appointments[registry->appointment_count++] = row;
    }
    return row;
}

void reg_snapshot(const Registry *registry, Snapshot *snapshot)
{
    snapshot->member_count = registry->member_count;
    snapshot->appointment_count = registry->appointment_count;
    snapshot->next_appointment = registry->next_appointment;
    memcpy(snapshot->members, registry->members,
           sizeof(Member) * (size_t)registry->member_count);
    memcpy(snapshot->appointments, registry->appointments,
           sizeof(Appointment) * (size_t)registry->appointment_count);
}

void reg_restore(Registry *registry, const Snapshot *snapshot)
{
    registry->member_count = snapshot->member_count;
    registry->appointment_count = snapshot->appointment_count;
    registry->next_appointment = snapshot->next_appointment;
    memcpy(registry->members, snapshot->members,
           sizeof(Member) * (size_t)snapshot->member_count);
    memcpy(registry->appointments, snapshot->appointments,
           sizeof(Appointment) * (size_t)snapshot->appointment_count);
}

int reg_member_count(const Registry *registry)
{
    return registry->member_count;
}
