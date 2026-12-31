// SPDX-License-Identifier: BSD-3-Clause
#include "windowstablet.h"

#ifdef OTQT6_WINTAB
#include <QGuiApplication>
#include <QtGui/private/qguiapplication_p.h>
#endif

WindowsTablet::Selection WindowsTablet::configure(const QString &mode) {
#ifdef OTQT6_WINTAB
  // The native interface has no source or binary compatibility guarantee.
  if (qGuiApp && qGuiApp->platformName() == "windows" &&
      QLatin1String(qVersion()) == "6.8.3") {
    using Interface = QNativeInterface::Private::QWindowsApplication;
    return selectMode(mode, qGuiApp->nativeInterface<Interface>());
  }
#else
  Q_UNUSED(mode)
#endif
  return {};
}
