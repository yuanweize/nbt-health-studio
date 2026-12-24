// SPDX-License-Identifier: MPL-2.0
/* The page in NBT Manager's phone app (capability `companion`): the same
 * health summary, every value with its quality, the fault memory with a web
 * search per code (opened by the phone's own browser; nothing leaves the car
 * from here) and the trip. Read-only, except "read fault memory", which the
 * car still refuses unless parked. Without the companion (an older manager,
 * no phone paired) the car's Share report view gives a QR code instead. */
#ifndef HS_UI_PHONE_HPP
#define HS_UI_PHONE_HPP

#include "nbt/app/companion.hpp"
#include "ui/screens.hpp"

namespace hs {

class PhonePage {
 public:
  PhonePage() : tab_(0), first_(0), next_ms_(0), system_(0), selected_(-1), prompt_later_(false) {}
  bool init() { return companion_.init(); }
  bool available() const { return companion_.available(); }
  /* Publishes at most twice a second; returns a command from the phone. */
  Command update(const UiState& s);

 private:
  nbt::app::Companion companion_;
  int tab_;
  unsigned first_;
  uint64_t next_ms_;
  int system_, selected_;
  bool prompt_later_;
};

}  // namespace hs

#endif
