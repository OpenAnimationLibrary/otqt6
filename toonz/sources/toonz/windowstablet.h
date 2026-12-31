// SPDX-License-Identifier: BSD-3-Clause
#pragma once

#include <QString>

namespace WindowsTablet {

enum class Context { Unavailable, Inactive, Active };
enum class Source { NoPress, WindowsInk, WinTab, Other };

inline Source sourceFor(const QString &name) {
  if (name == "wintab") return Source::WinTab;
  if (name == "wmpointer") return Source::WindowsInk;
  return Source::Other;
}

struct Selection {
  Context winTab = Context::Unavailable;
  bool failed    = false;
};

Selection configure(const QString &mode);

// Automatic must not change Qt's default. Keep the readback separate from
// the setter result: Qt 6.8.3 can accept a request without opening a tablet.
template <class Interface>
Selection selectMode(const QString &mode, Interface *api) {
  if (!api) return {};

  const bool wantWinTab   = mode == "wintab";
  const bool explicitMode = wantWinTab || mode == "ink";
  const bool accepted     = !explicitMode || api->setWinTabEnabled(wantWinTab);
  const bool active       = api->isWinTabEnabled();
  return {active ? Context::Active : Context::Inactive,
          !accepted || (explicitMode && active != wantWinTab)};
}

}  // namespace WindowsTablet
