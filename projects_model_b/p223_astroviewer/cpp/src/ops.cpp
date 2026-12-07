#include "common.hpp"

namespace engine {
namespace ops {

namespace {
const std::vector<std::string> UPDATE_KEYS = {"id", "field", "value"};
const std::vector<std::string> REMOVE_KEYS = {"id"};

bool is_update_field(const std::string &field) {
    for (std::size_t i = 0; i < dom::UPDATE_FIELDS.size(); ++i) {
        if (dom::UPDATE_FIELDS[i] == field) {
            return true;
        }
    }
    return false;
}
}  // namespace

std::vector<std::string> do_register(reg::Registry &registry, jrn::Journal &journal,
                                     const std::vector<std::string> &tokens) {
    std::map<std::string, std::string> pairs = lex::parse_pairs(tokens, dom::REGISTER_KEYS);
    lex::require_keys(pairs, dom::REGISTER_KEYS);
    Entity ent = dom::build_entity(pairs);
    if (registry.get(ent.oid) != nullptr) {
        fail("DUP");
    }
    if (registry.is_full()) {
        fail("CAPACITY");
    }
    registry.insert(ent);
    journal.record_insert(ent.oid);
    return {"OK REGISTER id=" + ent.oid + " count=" + itos(registry.size())};
}

std::vector<std::string> do_update(reg::Registry &registry, jrn::Journal &journal,
                                   const std::vector<std::string> &tokens) {
    std::map<std::string, std::string> pairs = lex::parse_pairs(tokens, UPDATE_KEYS);
    lex::require_keys(pairs, UPDATE_KEYS);
    std::string oid = lex::decode_id(pairs.at("id"));
    std::string field = pairs.at("field");
    if (!is_update_field(field)) {
        fail("ARG");
    }
    const Entity *ent = registry.get(oid);
    if (ent == nullptr) {
        fail("NOT_FOUND");
    }
    FieldValue value = dom::decode_field(field, pairs.at("value"));
    Entity patched = dom::apply_field(*ent, field, value);
    journal.record_patch(*ent);
    registry.replace(patched);
    return {"OK UPDATE id=" + oid + " field=" + field + " value=" + dom::render_value(value)};
}

std::vector<std::string> do_remove(reg::Registry &registry, jrn::Journal &journal,
                                   const std::vector<std::string> &tokens) {
    std::map<std::string, std::string> pairs = lex::parse_pairs(tokens, REMOVE_KEYS);
    lex::require_keys(pairs, REMOVE_KEYS);
    std::string oid = lex::decode_id(pairs.at("id"));
    const Entity *ent = registry.get(oid);
    if (ent == nullptr) {
        fail("NOT_FOUND");
    }
    journal.record_delete(*ent);
    registry.drop(oid);
    return {"OK REMOVE id=" + oid + " count=" + itos(registry.size())};
}

std::vector<std::string> do_rollback(jrn::Journal &journal,
                                     const std::vector<std::string> &tokens) {
    return journal.rollback(tokens);
}

}  // namespace ops
}  // namespace engine
