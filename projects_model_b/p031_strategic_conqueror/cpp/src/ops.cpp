#include "common.hpp"
using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal), empire_() {}

Frame OperationEngine::capture() const {
  Frame frame;
  frame.world = registry_.snapshot();
  frame.empire = empire_;
  return frame;
}

bool OperationEngine::ready() const { return ready_; }
const Empire &OperationEngine::empire() const { return empire_; }
Registry &OperationEngine::registry() { return registry_; }

Status OperationEngine::init(const FieldMap &fields, vector<string> &out) {
  i64 regions = 0, gold = 0, troops = 0, capacity = 0;
  Status status = int_field(fields, "regions", -1, 1, MAX_REGIONS, regions);
  if (status != Status::Ok) return status;
  status = int_field(fields, "gold", -1, 0, MAX_GOLD, gold);
  if (status != Status::Ok) return status;
  status = int_field(fields, "troops", -1, 0, MAX_TROOPS, troops);
  if (status != Status::Ok) return status;
  status = int_field(fields, "capacity", max<i64>(10000, troops), 1, MAX_TROOPS, capacity);
  if (status != Status::Ok) return status;
  if (capacity < troops) return Status::Range;
  registry_.reset(static_cast<int>(regions));
  empire_.gold = gold;
  empire_.troops = troops;
  empire_.capacity = capacity;
  empire_.turn = 0;
  empire_.captured = 0;
  journal_.clear();
  ready_ = true;
  ostringstream line;
  line << "INIT REGIONS=" << regions << " GOLD=" << gold << " TROOPS=" << troops
       << " CAPACITY=" << capacity;
  out.push_back(line.str());
  return Status::Ok;
}

Status OperationEngine::march(const FieldMap &fields, vector<string> &out) {
  if (!ready_) return Status::NoInit;
  i64 region = 0, committed = 0;
  Status status = int_field(fields, "region", -1, 1, MAX_REGIONS, region);
  if (status != Status::Ok) return status;
  status = int_field(fields, "troops", -1, 1, MAX_TROOPS, committed);
  if (status != Status::Ok) return status;
  if (committed > empire_.troops) return Status::Troops;
  Territory *target = registry_.get(static_cast<int>(region));
  if (target == nullptr) return Status::NotFound;
  if (target->owner == 1) return Status::Owned;
  journal_.record(capture());
  i64 attack = committed * 100;
  i64 defense = territory_power(*target);
  i64 lost = 0, spoils = 0;
  string result = "repelled";
  if (attack > defense) {
    lost = min(committed, defense / 100 + 1);
    spoils = target->value * 2;
    target->owner = 1;
    empire_.gold += spoils;
    empire_.captured += 1;
    result = "captured";
  } else {
    lost = min(committed, committed / 2 + 1);
  }
  empire_.troops -= lost;
  empire_.turn += 1;
  ostringstream line;
  line << "MARCH RESULT=" << result << " REGION=" << region << " LOST=" << lost
       << " GAIN=" << spoils << " TROOPS=" << empire_.troops << " GOLD=" << empire_.gold;
  out.push_back(line.str());
  return Status::Ok;
}

Status OperationEngine::recruit(const FieldMap &fields, vector<string> &out) {
  if (!ready_) return Status::NoInit;
  i64 amount = 0;
  Status status = int_field(fields, "troops", -1, 1, MAX_TROOPS, amount);
  if (status != Status::Ok) return status;
  if (amount > empire_.capacity - empire_.troops) return Status::Capacity;
  i64 cost = amount * RECRUIT_COST;
  if (cost > empire_.gold) return Status::Gold;
  journal_.record(capture());
  empire_.troops += amount;
  empire_.gold -= cost;
  empire_.turn += 1;
  ostringstream line;
  line << "RECRUIT ADDED=" << amount << " COST=" << cost << " TROOPS=" << empire_.troops
       << " GOLD=" << empire_.gold;
  out.push_back(line.str());
  return Status::Ok;
}

Status OperationEngine::rollback(const FieldMap &fields, vector<string> &out) {
  if (!ready_) return Status::NoInit;
  i64 steps = 0;
  Status status = int_field(fields, "steps", -1, 1, MAX_FRAMES, steps);
  if (status != Status::Ok) return status;
  Frame frame;
  status = journal_.rewind(static_cast<int>(steps), frame);
  if (status != Status::Ok) return status;
  registry_.restore(frame.world);
  empire_ = frame.empire;
  ostringstream line;
  line << "ROLLBACK STEPS=" << steps << " TURN=" << empire_.turn << " GOLD=" << empire_.gold
       << " TROOPS=" << empire_.troops << " TERRITORIES=" << registry_.count();
  out.push_back(line.str());
  return Status::Ok;
}
