#include "common.h"

int64_t dom_total(const Profile *profile) {
    return profile->cpu + profile->mem + profile->io;
}

int64_t dom_hotspot(const Profile *profile) {
    return 4 * profile->cpu + 2 * profile->mem + profile->io + 3 * profile->calls;
}

int64_t dom_metric(const Profile *profile, const char *name) {
    if (strcmp(name, "total") == 0) {
        return dom_total(profile);
    }
    if (strcmp(name, "cpu") == 0) {
        return profile->cpu;
    }
    if (strcmp(name, "mem") == 0) {
        return profile->mem;
    }
    if (strcmp(name, "io") == 0) {
        return profile->io;
    }
    return profile->calls;
}

Profile dom_make(const Request *request) {
    Profile profile;
    memset(&profile, 0, sizeof(profile));
    strncpy(profile.id, request->id, sizeof(profile.id) - 1);
    profile.cpu = request->cpu;
    profile.mem = request->mem;
    profile.io = request->io;
    profile.calls = request->calls;
    return profile;
}

Profile dom_with_metric(const Profile *profile, const char *name, int64_t value) {
    Profile changed = *profile;
    if (strcmp(name, "cpu") == 0) {
        changed.cpu = value;
    } else if (strcmp(name, "mem") == 0) {
        changed.mem = value;
    } else if (strcmp(name, "io") == 0) {
        changed.io = value;
    } else if (strcmp(name, "calls") == 0) {
        changed.calls = value;
    }
    return changed;
}
