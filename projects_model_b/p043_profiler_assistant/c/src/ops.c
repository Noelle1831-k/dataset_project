#include "common.h"

static void ops_alert(Output *out, const Profile *profile) {
    if (dom_hotspot(profile) < 500000) {
        return;
    }
    met_add(out, "ALERT id=%s hotspot=%" PRId64, profile->id, dom_hotspot(profile));
}

void ops_register(const Request *request, Registry *registry, Journal *journal, Output *out) {
    Profile profile = dom_make(request);
    if (!reg_register(registry, &profile)) {
        met_add(out, "ERR DUPLICATE");
        return;
    }
    jrn_record_register(journal, profile.id);
    met_add(out, "OK REGISTER id=%s", profile.id);
    ops_alert(out, &profile);
}

void ops_update(const Request *request, Registry *registry, Journal *journal, Output *out) {
    Profile *current = reg_get(registry, request->id);
    if (current == NULL) {
        met_add(out, "ERR NOT_FOUND");
        return;
    }
    Profile before = *current;
    Profile after = dom_with_metric(&before, request->field, request->value);
    reg_replace(registry, &after);
    jrn_record_update(journal, &before);
    met_add(out, "OK UPDATE id=%s %s=%" PRId64, after.id, request->field, request->value);
    ops_alert(out, &after);
}

void ops_remove(const Request *request, Registry *registry, Journal *journal, Output *out) {
    Profile removed;
    if (!reg_remove(registry, request->id, &removed)) {
        met_add(out, "ERR NOT_FOUND");
        return;
    }
    jrn_record_remove(journal, &removed);
    met_add(out, "OK REMOVE id=%s", removed.id);
}

void ops_rollback(const Request *request, Registry *registry, Journal *journal, Output *out) {
    int undone = jrn_undo(journal, registry, (int)request->steps);
    met_add(out, "OK ROLLBACK undone=%d remaining=%zu",
            undone, jrn_remaining(journal));
}
