#include "common.h"

const char *const DOM_TRACKS[3] = {"skill", "stealth", "weapon"};

int64_t dom_effective(const Vigilante *vig) {
    return vig->skill * 3 + vig->stealth * 2 + vig->weapon * 5;
}

const char *dom_status(const Vigilante *vig) {
    if (vig->heat >= 60) {
        return "LOCKDOWN";
    }
    if (vig->heat >= 40) {
        return "ALERT";
    }
    return "CLEAR";
}

const char *dom_alert(const Vigilante *vig) {
    return vig->heat >= 40 ? "HIGH" : "LOW";
}

void dom_add_heat(Vigilante *vig, int64_t amount) {
    vig->heat += amount;
    if (vig->heat > 99) {
        vig->heat = 99;
    }
}

void dom_add_score(Vigilante *vig, int64_t amount) {
    vig->score += amount;
    if (vig->score < 0) {
        vig->score = 0;
    }
}

int64_t dom_track_value(const Vigilante *vig, const char *track) {
    if (strcmp(track, "skill") == 0) {
        return vig->skill;
    }
    if (strcmp(track, "stealth") == 0) {
        return vig->stealth;
    }
    return vig->weapon;
}

void dom_set_track(Vigilante *vig, const char *track, int64_t value) {
    if (strcmp(track, "skill") == 0) {
        vig->skill = value;
    } else if (strcmp(track, "stealth") == 0) {
        vig->stealth = value;
    } else {
        vig->weapon = value;
    }
}

Vigilante dom_build_vigilante(const char *vid, int64_t skill, int64_t stealth) {
    Vigilante vig;
    memset(&vig, 0, sizeof(vig));
    snprintf(vig.vid, sizeof(vig.vid), "%s", vid);
    vig.skill = skill;
    vig.stealth = stealth;
    return vig;
}

Campaign dom_build_campaign(int64_t districts, int64_t budget) {
    Campaign camp;
    camp.districts = districts;
    camp.budget = budget;
    camp.turn = 0;
    camp.initialized = true;
    return camp;
}

int64_t dom_track_cap(const char *track) {
    if (strcmp(track, "skill") == 0 || strcmp(track, "stealth") == 0) {
        return 10;
    }
    return 5;
}

int64_t dom_upgrade_cost(const char *track) {
    if (strcmp(track, "skill") == 0) {
        return 9;
    }
    if (strcmp(track, "stealth") == 0) {
        return 7;
    }
    return 12;
}
