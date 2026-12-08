#include "common.h"

int reg_count_chars(const Registry *reg) {
    int total = 0;
    for (int i = 0; i < reg->char_count; ++i) {
        if (reg->chars[i].active) {
            ++total;
        }
    }
    return total;
}

int reg_count_parties(const Registry *reg) {
    int total = 0;
    for (int i = 0; i < reg->party_count; ++i) {
        if (reg->parties[i].active) {
            ++total;
        }
    }
    return total;
}

Character *reg_find_char(Registry *reg, const char *cid) {
    for (int i = 0; i < reg->char_count; ++i) {
        if (reg->chars[i].active && strcmp(reg->chars[i].cid, cid) == 0) {
            return &reg->chars[i];
        }
    }
    return NULL;
}

const Character *reg_find_char_const(const Registry *reg, const char *cid) {
    for (int i = 0; i < reg->char_count; ++i) {
        if (reg->chars[i].active && strcmp(reg->chars[i].cid, cid) == 0) {
            return &reg->chars[i];
        }
    }
    return NULL;
}

Party *reg_find_party(Registry *reg, const char *pid) {
    for (int i = 0; i < reg->party_count; ++i) {
        if (reg->parties[i].active && strcmp(reg->parties[i].pid, pid) == 0) {
            return &reg->parties[i];
        }
    }
    return NULL;
}

int reg_slot_for(const Registry *reg, const char *cid) {
    for (int i = 0; i < reg->char_count; ++i) {
        if (strcmp(reg->chars[i].cid, cid) == 0) {
            return i;
        }
    }
    return -1;
}

bool reg_add_char(Registry *reg, const Character *ch) {
    int slot = reg_slot_for(reg, ch->cid);
    if (slot >= 0) {
        reg->chars[slot] = *ch;
        return true;
    }
    if (reg->char_count >= MAX_CHARS) {
        return false;
    }
    reg->chars[reg->char_count] = *ch;
    reg->char_count += 1;
    return true;
}

int reg_drop_char(Registry *reg, const char *cid) {
    int slot = -1;
    for (int i = 0; i < reg->char_count; ++i) {
        if (reg->chars[i].active && strcmp(reg->chars[i].cid, cid) == 0) {
            slot = i;
            break;
        }
    }
    if (slot < 0) {
        return -1;
    }
    reg->chars[slot].active = false;
    int touched = 0;
    for (int i = 0; i < reg->party_count; ++i) {
        Party *party = &reg->parties[i];
        if (!party->active) {
            continue;
        }
        int keep = 0;
        bool present = false;
        for (int m = 0; m < party->member_count; ++m) {
            if (strcmp(party->members[m], cid) == 0) {
                present = true;
                continue;
            }
            if (keep != m) {
                memcpy(party->members[keep], party->members[m], ID_BUF);
            }
            ++keep;
        }
        if (!present) {
            continue;
        }
        party->member_count = keep;
        ++touched;
        if (keep == 0) {
            party->active = false;
        }
    }
    return touched;
}

bool reg_add_party(Registry *reg, const Party *party) {
    if (party->member_count > MAX_MEMBERS) {
        return false;
    }
    int slot = -1;
    for (int i = 0; i < reg->party_count; ++i) {
        if (strcmp(reg->parties[i].pid, party->pid) == 0) {
            slot = i;
            break;
        }
    }
    if (slot >= 0) {
        reg->parties[slot] = *party;
        return true;
    }
    if (reg->party_count >= MAX_PARTIES) {
        return false;
    }
    reg->parties[reg->party_count] = *party;
    reg->party_count += 1;
    return true;
}
