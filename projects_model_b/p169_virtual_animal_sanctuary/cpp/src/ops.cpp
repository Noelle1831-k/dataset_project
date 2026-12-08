#include "common.hpp"

using namespace std;

namespace engine {

string Engine::rescue(const Args& args) {
  const string& ident = args.at("id");
  if (registry->known(ident)) {
    throw RequestError(Status::BadArg, "DUP");
  }
  const string& habitat = args.at("habitat");
  if (registry->occupancy_of(habitat) >= kCapacity.at(habitat)) {
    throw RequestError(Status::NotFound, "CAPACITY");
  }
  Animal animal = build_animal(ident, args.at("species"), habitat,
                               stoll(args.at("health")));
  journal->record(registry->snapshot());
  registry->add(animal);
  ostringstream out;
  out << "OK RESCUE id=" << animal.ident << " species=" << animal.species
      << " habitat=" << animal.habitat << " wellness=" << animal.wellness
      << " health=" << animal.health;
  return out.str();
}

string Engine::care(const Args& args) {
  Animal* animal = registry->get(args.at("id"));
  if (animal == nullptr) {
    throw RequestError(Status::NotFound, "NOTFOUND");
  }
  if (animal->status != "active") {
    throw RequestError(Status::BadArg, "STATE");
  }
  journal->record(registry->snapshot());
  apply_care(*animal, args.at("kind"), stoll(args.at("units")));
  ostringstream out;
  out << "OK CARE id=" << animal->ident << " wellness=" << animal->wellness
      << " health=" << animal->health << " units=" << args.at("units")
      << " care=" << animal->care_units;
  return out.str();
}

string Engine::release(const Args& args) {
  Animal* animal = registry->get(args.at("id"));
  if (animal == nullptr) {
    throw RequestError(Status::NotFound, "NOTFOUND");
  }
  if (!can_release(*animal)) {
    throw RequestError(Status::BadArg, "STATE");
  }
  journal->record(registry->snapshot());
  registry->mark_released(*animal);
  const i64 total = registry->size();
  const i64 conservation = total == 0 ? 0
      : registry->released * kConservationScale / total;
  ostringstream out;
  out << "OK RELEASE id=" << animal->ident << " status=" << animal->status
      << " conservation=" << conservation;
  return out.str();
}

}  // namespace engine
