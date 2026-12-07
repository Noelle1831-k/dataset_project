#include "common.h"

static const char PITCH_NAMES[12][4] = {
    "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"
};
static const int MAJOR_INTERVALS[7] = {0, 2, 4, 5, 7, 9, 11};
static const int MINOR_INTERVALS[7] = {0, 2, 3, 5, 7, 8, 10};
static const int MAJOR_SIGNATURE[12] = {0, 7, 2, 0, 4, -1, 6, 1, 0, 3, 0, 5};
static const int MINOR_SIGNATURE[12] = {-3, 4, -1, 6, 1, -4, 3, -2, 5, 0, 7, 2};

StatusCode dom_build_track(const char *id, const int *notes, int count, Track *out)
{
    int index;
    if (id == NULL || notes == NULL || out == NULL) return ST_BAD_ARG;
    if (strlen(id) == 0 || strlen(id) > MAX_ID || count < 1 || count > MAX_NOTES) return ST_BAD_ARG;
    memset(out, 0, sizeof(*out));
    strcpy(out->id, id);
    for (index = 0; index < count; ++index) {
        if (notes[index] < 0 || notes[index] > 11) return ST_BAD_ARG;
        out->notes[index] = notes[index];
    }
    out->note_count = count;
    out->tonic = -1;
    return ST_OK;
}

int dom_signature_index(int tonic, const char *mode)
{
    int pc = (tonic + 12) % 12;
    if (mode != NULL && strcmp(mode, "minor") == 0) return MINOR_SIGNATURE[pc];
    return MAJOR_SIGNATURE[pc];
}

void dom_signature_text(int index, char *out, size_t cap)
{
    if (index > 0) snprintf(out, cap, "%ds", index);
    else if (index < 0) snprintf(out, cap, "%df", -index);
    else snprintf(out, cap, "0");
}

const int *dom_scale(const char *mode)
{
    if (mode != NULL && strcmp(mode, "minor") == 0) return MINOR_INTERVALS;
    return MAJOR_INTERVALS;
}

void dom_key_token(int tonic, const char *mode, char *out, size_t cap)
{
    int pc = (tonic + 12) % 12;
    snprintf(out, cap, "%s:%s", PITCH_NAMES[pc], mode == NULL ? "major" : mode);
}
