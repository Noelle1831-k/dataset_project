#include "common.h"

int dom_role_from_text(const char *text)
{
    if (strcmp(text, "adult") == 0) {
        return ROLE_ADULT;
    }
    if (strcmp(text, "child") == 0) {
        return ROLE_CHILD;
    }
    if (strcmp(text, "senior") == 0) {
        return ROLE_SENIOR;
    }
    return -1;
}

const char *dom_role_name(int role)
{
    if (role == ROLE_ADULT) {
        return "adult";
    }
    if (role == ROLE_CHILD) {
        return "child";
    }
    if (role == ROLE_SENIOR) {
        return "senior";
    }
    return "unknown";
}

bool dom_profile_valid(const Member *member)
{
    if (member == NULL || member->id[0] == '\0' || member->name[0] == '\0') {
        return false;
    }
    if (member->age < 0 || member->age > 120) {
        return false;
    }
    if (member->role < ROLE_ADULT || member->role > ROLE_SENIOR) {
        return false;
    }
    if (member->weight10 < 100 || member->weight10 > 5000) {
        return false;
    }
    if (member->height_cm < 30 || member->height_cm > 250) {
        return false;
    }
    if (member->goal < 0 || member->goal > 50000) {
        return false;
    }
    return member->logs >= 0;
}
