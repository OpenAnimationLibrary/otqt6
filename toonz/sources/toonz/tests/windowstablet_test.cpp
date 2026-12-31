// SPDX-License-Identifier: BSD-3-Clause
#include "../windowstablet.h"

#include <QGuiApplication>
#include <iostream>

namespace {
using namespace WindowsTablet;

struct FakeTablet {
  bool active   = false;
  bool accepted = true;
  bool respond  = true;
  int calls     = 0;

  bool isWinTabEnabled() const { return active; }
  bool setWinTabEnabled(bool enabled) {
    ++calls;
    if (accepted && respond) active = enabled;
    return accepted;
  }
};

bool testSelection() {
  if (sourceFor("wintab") != Source::WinTab ||
      sourceFor("wmpointer") != Source::WindowsInk ||
      sourceFor("unknown") != Source::Other)
    return false;
  FakeTablet tablet;
  const auto automatic = selectMode("auto", &tablet);
  if (tablet.calls || automatic.failed || automatic.winTab != Context::Inactive)
    return false;

  const auto winTab = selectMode("wintab", &tablet);
  if (winTab.failed || winTab.winTab != Context::Active) return false;
  if (selectMode("auto", &tablet).winTab != Context::Active ||
      selectMode("unknown", &tablet).winTab != Context::Active ||
      tablet.calls != 1)
    return false;

  tablet.accepted     = false;
  const auto rejected = selectMode("ink", &tablet);
  if (!rejected.failed || rejected.winTab != Context::Active) return false;

  tablet.accepted = true;
  const auto ink  = selectMode("ink", &tablet);
  if (ink.failed || ink.winTab != Context::Inactive) return false;

  // The Windows plugin can return true even if no driver opened a context.
  tablet.respond           = false;
  const auto missingDriver = selectMode("wintab", &tablet);
  return missingDriver.failed && missingDriver.winTab == Context::Inactive &&
         selectMode<FakeTablet>("wintab", nullptr).winTab ==
             Context::Unavailable;
}
}  // namespace

int main(int argc, char **argv) {
  QGuiApplication app(argc, argv);
  if (!testSelection()) {
    std::cerr << "Tablet selection regression\n";
    return 1;
  }

  // Automatic never changes driver state. Check that the packaged Qt kit
  // actually exposes the interface without requiring connected hardware.
  const auto current   = WindowsTablet::configure("auto");
  const bool available = current.winTab != WindowsTablet::Context::Unavailable;
  std::cout << "Qt " << qVersion() << ", tablet selector "
            << (available ? "available" : "unavailable") << '\n';
  if (app.arguments().contains("--require-selector") && !available) return 1;
  if (app.arguments().contains("--public-only") && available) return 1;
  return 0;
}
