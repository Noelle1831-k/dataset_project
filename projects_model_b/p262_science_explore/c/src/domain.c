#include "common.h"

static const char *const kDomainNames[DOM_COUNT] = {"physics", "chemistry", "biology"};
static const char *const kInstrumentNames[INS_COUNT] = {
    "microscope", "calorimeter", "telescope", "reactor", "sequencer"};
static const InsId kPolicy[DOM_COUNT][2] = {
    {INS_TELESCOPE, INS_CALORIMETER},
    {INS_CALORIMETER, INS_REACTOR},
    {INS_MICROSCOPE, INS_SEQUENCER},
};

const char *dom_name(DomId id) {
    if (id < 0 || id >= DOM_COUNT) {
        return "unknown";
    }
    return kDomainNames[id];
}

const char *dom_instrument_name(InsId id) {
    if (id < 0 || id >= INS_COUNT) {
        return "unknown";
    }
    return kInstrumentNames[id];
}

int dom_lookup_domain(const char *text, DomId *out) {
    for (int index = 0; index < DOM_COUNT; ++index) {
        if (strcmp(text, kDomainNames[index]) == 0) {
            *out = (DomId)index;
            return 0;
        }
    }
    return -1;
}

int dom_lookup_instrument(const char *text, InsId *out) {
    for (int index = 0; index < INS_COUNT; ++index) {
        if (strcmp(text, kInstrumentNames[index]) == 0) {
            *out = (InsId)index;
            return 0;
        }
    }
    return -1;
}

int dom_policy_allows(DomId domain, InsId instrument) {
    if (domain < 0 || domain >= DOM_COUNT) {
        return 0;
    }
    return kPolicy[domain][0] == instrument || kPolicy[domain][1] == instrument;
}

int dom_build(const char *sid, DomId domain, InsId instrument, int64_t calibration,
              Session *out, Ctx *ctx) {
    if (domain < 0 || domain >= DOM_COUNT) {
        return ctx_fail(ctx, ST_BAD_ARG, "BAD_DOMAIN");
    }
    if (instrument < 0 || instrument >= INS_COUNT) {
        return ctx_fail(ctx, ST_BAD_ARG, "BAD_INSTRUMENT");
    }
    if (!dom_policy_allows(domain, instrument)) {
        return ctx_fail(ctx, ST_BAD_ARG, "POLICY_INSTRUMENT");
    }
    if (calibration < 0 || calibration > CALIBRATION_HIGH) {
        return ctx_fail(ctx, ST_BAD_ARG, "RANGE");
    }
    memset(out, 0, sizeof(*out));
    memcpy(out->sid, sid, strlen(sid) + 1);
    out->domain = domain;
    out->instrument = instrument;
    out->calibration = calibration;
    out->trial_count = 0;
    return 0;
}

int dom_check_trial(int64_t value, int trial_count, Ctx *ctx) {
    if (value < TRIAL_LOW || value > TRIAL_HIGH) {
        return ctx_fail(ctx, ST_BAD_ARG, "RANGE");
    }
    if (trial_count >= MAX_TRIALS) {
        return ctx_fail(ctx, ST_BAD_ARG, "CAPACITY");
    }
    return 0;
}

static void dom_sort_trials(const Session *session, int64_t *ordered) {
    const int count = session->trial_count;
    for (int index = 0; index < count; ++index) {
        ordered[index] = session->trials[index];
    }
    for (int index = 1; index < count; ++index) {
        const int64_t key = ordered[index];
        int slot = index - 1;
        while (slot >= 0 && ordered[slot] > key) {
            ordered[slot + 1] = ordered[slot];
            slot -= 1;
        }
        ordered[slot + 1] = key;
    }
}

int64_t dom_median(const Session *session) {
    int64_t ordered[MAX_TRIALS];
    if (session->trial_count <= 0) {
        return 0;
    }
    dom_sort_trials(session, ordered);
    return ordered[(session->trial_count - 1) / 2];
}

int64_t dom_spread(const Session *session) {
    int64_t ordered[MAX_TRIALS];
    if (session->trial_count < 2) {
        return 0;
    }
    dom_sort_trials(session, ordered);
    return ordered[session->trial_count - 1] - ordered[0];
}

int64_t dom_outliers(const Session *session) {
    int64_t total = 0;
    if (session->trial_count <= 0) {
        return 0;
    }
    const int64_t middle = dom_median(session);
    const int64_t window = dom_spread(session);
    for (int index = 0; index < session->trial_count; ++index) {
        int64_t delta = session->trials[index] - middle;
        if (delta < 0) {
            delta = -delta;
        }
        if (delta * 2 > window && delta > 40) {
            total += 1;
        }
    }
    return total;
}

int64_t dom_density_bonus(int trial_count) {
    return trial_count >= MAX_TRIALS ? 1600 : 0;
}

const char *dom_classify(const Session *session, int64_t score) {
    if (session->trial_count <= 0) {
        return "sparse";
    }
    if (score >= ELITE_THRESHOLD) {
        return "elite";
    }
    return "nominal";
}
