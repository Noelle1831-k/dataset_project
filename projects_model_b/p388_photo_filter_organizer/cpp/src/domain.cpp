#include "common.hpp"

using namespace std;

namespace engine {

const vector<string> &style_names() {
  // Fixed enum order shared by every subsystem.
  static const vector<string> names = {"WARM", "COOL", "MONO", "VINTAGE", "NEON"};
  return names;
}

Filter::Filter(const string &ident, const string &label, const string &group,
               const string &look, i64 score,
               const vector<string> &labels, i64 applied)
    : id(ident), name(label), category(group), style(look), rating(score),
      uses(applied), tags(labels) {}

string Filter::tag_text() const {
  // Render tags as a canonical comma joined list, or "-" when empty.
  if (tags.empty()) {
    return "-";
  }
  string joined;
  for (size_t index = 0; index < tags.size(); ++index) {
    if (index > 0) {
      joined.push_back(',');
    }
    joined += tags[index];
  }
  return joined;
}

string Filter::category_text() const {
  // Render the category marker, defaulting to "-" when unset.
  return category.empty() ? string("-") : category;
}

string Filter::to_row() const {
  // Canonical FILTER output row.
  char buffer[32];
  string row = id + " " + style + " ";
  snprintf(buffer, sizeof(buffer), "%lld ", rating);
  row += buffer;
  snprintf(buffer, sizeof(buffer), "%lld ", uses);
  row += buffer;
  row += category_text() + " " + tag_text();
  return row;
}

i64 dom_rating(const string &raw) {
  // Rating decode with a domain specific error code.
  try {
    return lex_int(raw, 0, 100);
  } catch (const Error &) {
    throw Error("BAD_RATING");
  }
}

i64 dom_uses(const string &raw) {
  // Use counter decode with a domain specific error code.
  try {
    return lex_int(raw, 0, 1000000);
  } catch (const Error &) {
    throw Error("BAD_USES");
  }
}

bool dom_is_id(const string &raw) {
  // Identifier charset: alphanumerics plus underscore and hyphen.
  if (raw.empty() || raw.size() > 64) {
    return false;
  }
  for (char ch : raw) {
    if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
      return false;
    }
  }
  return true;
}

Filter dom_clone(const Filter &filter) {
  // Copy a record so journal snapshots never alias live state.
  return Filter(filter.id, filter.name, filter.category, filter.style,
                filter.rating, filter.tags, filter.uses);
}

static string field_or(const Fields &fields, const string &key,
                       const string &fallback) {
  // Look up a raw field value, returning the documented default when absent.
  Fields::const_iterator found = fields.find(key);
  if (found == fields.end()) {
    return fallback;
  }
  return found->second;
}

Filter dom_build(const Fields &fields) {
  // Decode and validate a REGISTER field map into a record.
  string ident = field_or(fields, "id", "");
  if (!dom_is_id(ident)) {
    throw Error("BAD_SYNTAX");
  }
  string label = lex_text(field_or(fields, "name", "-"), true);
  string group = lex_text(field_or(fields, "category", "-"), true);
  string look = lex_style(field_or(fields, "style", ""));
  i64 score = dom_rating(field_or(fields, "rating", ""));
  vector<string> labels = lex_tags(field_or(fields, "tags", "-"));
  i64 applied = 0;
  if (fields.find("uses") != fields.end()) {
    applied = dom_uses(fields.at("uses"));
  }
  return Filter(ident, label, group, look, score, labels, applied);
}

}  // namespace engine
