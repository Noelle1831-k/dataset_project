#include "common.hpp"
namespace engine {
using namespace std;

namespace {
constexpr i64 kMaxId = 1000000;
constexpr i64 kMaxValue = 1000000;
constexpr size_t kMaxToken = 12;
}

string require_token(const string& text, Status status) {
    if (text.empty() || text.size() > kMaxToken) throw ProtocolError{status};
    for (const char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_') {
            throw ProtocolError{status};
        }
    }
    return text;
}

Record make_record(const string& id_text, const string& group,
                   const string& value_text, const string& tag) {
    Record record;
    record.id = parse_integer(id_text, 1, kMaxId, Status::BadId);
    record.value = parse_integer(value_text, 0, kMaxValue, Status::BadValue);
    record.group = require_token(group, Status::BadGroup);
    record.tag = require_token(tag, Status::BadTag);
    return record;
}

string row_line(const Record& record) {
    return "ROW id=" + to_string(record.id) + " group=" + record.group +
           " value=" + to_string(record.value) + " tag=" + record.tag;
}
}  // namespace engine
