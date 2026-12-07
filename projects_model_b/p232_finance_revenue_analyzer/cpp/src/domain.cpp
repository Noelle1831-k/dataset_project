#include "common.hpp"
using namespace std;

namespace engine {
namespace {
bool valid_word(const string& value) {
    return !value.empty() && value.size() <= 32 &&
           value.find('=') == string::npos && value.find(':') == string::npos;
}
}

Source dom_build(const string& id, const string& name,
                 const string& category, i64 target) {
    if (!valid_word(id) || !valid_word(name)) throw CliError(Status::Arg);
    if (category != "product" && category != "service" &&
        category != "subscription" && category != "other") {
        throw CliError(Status::Arg);
    }
    if (target < 0 || target > MAX_MONEY) throw CliError(Status::Range);
    Source source;
    source.id = id;
    source.name = name;
    source.category = category;
    source.target = target;
    source.revenue = 0;
    return source;
}

Source dom_clone(const Source& source) {
    return Source{source.id, source.name, source.category,
                  source.target, source.revenue};
}

i64 dom_attainment(const Source& source) {
    if (source.target <= 0) return 0;
    return source.revenue * 10000LL / source.target;
}

bool dom_over_target(const Source& source) {
    return source.revenue >= source.target;
}
}
