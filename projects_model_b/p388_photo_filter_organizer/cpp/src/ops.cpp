#include "common.hpp"

using namespace std;
using namespace engine;

static string field_or(const Fields &fields, const string &key,
                       const string &fallback) {
  // Raw field lookup with a documented default.
  Fields::const_iterator found = fields.find(key);
  if (found == fields.end()) {
    return fallback;
  }
  return found->second;
}

static bool has_field(const Fields &fields, const string &key) {
  // Presence probe used by the UPDATE branch selector.
  return fields.find(key) != fields.end();
}

vector<string> engine::ops_register(Registry &registry, Journal &,
                                    const Fields &fields) {
  // Validate a new record and reject identifiers already in use.
  Filter record = dom_build(fields);
  if (registry.has(record.id)) {
    throw Error("DUP_ID");
  }
  registry.insert(record);
  char buffer[64];
  snprintf(buffer, sizeof(buffer), "%lld", record.rating);
  vector<string> lines;
  lines.push_back("OK REGISTERED " + record.id + " " + record.style + " " +
                  buffer);
  return lines;
}

vector<string> engine::ops_update(Registry &registry, Journal &journal,
                                  const Fields &fields) {
  // Apply selected field mutations behind a pre-image journal snapshot.
  const Filter *record = registry.get(field_or(fields, "id", ""));
  if (record == nullptr) {
    throw Error("NOT_FOUND");
  }
  const bool present = has_field(fields, "rating") ||
                       has_field(fields, "style") ||
                       has_field(fields, "category") ||
                       has_field(fields, "tags") || has_field(fields, "uses");
  if (!present) {
    throw Error("NO_FIELDS");
  }
  Filter draft = dom_clone(*record);
  if (has_field(fields, "rating")) {
    draft.rating = dom_rating(fields.at("rating"));
  }
  if (has_field(fields, "style")) {
    draft.style = lex_style(fields.at("style"));
  }
  if (has_field(fields, "category")) {
    draft.category = lex_text(fields.at("category"), true);
  }
  if (has_field(fields, "tags")) {
    draft.tags = lex_tags(fields.at("tags"));
  }
  if (has_field(fields, "uses")) {
    draft.uses = dom_uses(fields.at("uses"));
  }
  journal.record(record->id, record);
  registry.replace(draft);
  char buffer[64];
  snprintf(buffer, sizeof(buffer), "%lld %lld", draft.rating, draft.uses);
  vector<string> lines;
  lines.push_back("OK UPDATED " + draft.id + " " + buffer);
  return lines;
}

vector<string> engine::ops_remove(Registry &registry, Journal &journal,
                                  const Fields &fields) {
  // Delete a record while journalling its pre-image for rollback.
  const Filter *record = registry.get(field_or(fields, "id", ""));
  if (record == nullptr) {
    throw Error("NOT_FOUND");
  }
  const string ident = record->id;
  journal.record(ident, record);
  registry.remove(ident);
  char buffer[64];
  snprintf(buffer, sizeof(buffer), "%lld", static_cast<i64>(registry.size()));
  vector<string> lines;
  lines.push_back("OK REMOVED " + ident + " " + buffer);
  return lines;
}

vector<string> engine::ops_rollback(Registry &registry, Journal &journal,
                                    const Fields &fields) {
  // Replay the journal backwards by a bounded number of steps.
  const string raw = field_or(fields, "steps", "");
  if (raw.empty()) {
    throw Error("BAD_STEPS");
  }
  for (char ch : raw) {
    if (!isdigit(static_cast<unsigned char>(ch))) {
      throw Error("BAD_STEPS");
    }
  }
  i64 steps = 0;
  for (char ch : raw) {
    if (steps <= 100000) {
      steps = steps * 10 + (ch - '0');
    }
  }
  if (steps > 100000) {
    throw Error("BAD_STEPS");
  }
  i64 applied = journal.replay(registry, steps);
  char buffer[64];
  snprintf(buffer, sizeof(buffer), "%lld %lld", applied, journal.depth());
  vector<string> lines;
  lines.push_back("OK ROLLED_BACK " + string(buffer));
  return lines;
}

vector<string> engine::ops_alerts(const Registry &registry) {
  // Policy alerts for cold ratings and hot usage counts.
  vector<string> lines;
  i64 cold_count = 0;
  i64 hot_count = 0;
  for (const Filter &record : registry.values()) {
    if (record.rating < 60) {
      cold_count += 1;
    } else if (record.uses >= 500) {
      hot_count += 1;
    }
  }
  char buffer[64];
  snprintf(buffer, sizeof(buffer), "%lld %lld", cold_count, hot_count);
  lines.push_back("ALERTS " + string(buffer));
  return lines;
}
