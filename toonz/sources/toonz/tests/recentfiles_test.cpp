// SPDX-License-Identifier: BSD-3-Clause
#include "../recentfilesettings.h"

#include <QFile>
#include <QTemporaryDir>

#include <iostream>

namespace {
QStringList split(const QString &text) {
  QStringList result;
  for (QChar c : text) result.append(QString(c));
  return result;
}

bool check(const QStringList &scenes, const QStringList &projects,
           const QStringList &expected, const QStringList &expectedProjects) {
  QTemporaryDir dir;
  if (!dir.isValid()) return false;
  const QString file = dir.filePath("RecentFiles.ini");
  {
    QSettings out(file, QSettings::IniFormat);
    out.setValue("Scenes", scenes);
    out.setValue("SceneProjects", projects);
    out.setValue("Levels", scenes);
    out.setValue("FlipbookImages", scenes);
    out.sync();
    if (out.status() != QSettings::NoError) return false;
  }

  // Reopen under a new path to bypass QSettings' in-process value cache.
  const QString copy = dir.filePath("reopened.ini");
  if (!QFile::copy(file, copy)) return false;
  QSettings in(copy, QSettings::IniFormat);
  QStringList names{"stale"};
  using RecentFileSettings::readPaths;
  return readPaths(in, "Scenes", &names) == expected &&
         names == expectedProjects && readPaths(in, "Levels") == expected &&
         readPaths(in, "FlipbookImages") == expected &&
         readPaths(in, "Missing").isEmpty();
}
}  // namespace

int main() {
  const QString scene =
      R"(C:\OTQt6-Alpha-2-Windows-x64\OTQt6\portablestuff\sandbox\scenes\SceneTest.tnz)";
  const QString other = QStringLiteral("C:/Work/\u52d5\u753b, take 2.tnz");
  const QString unc   = R"(\\studio\share\scene.tnz)";
  QStringList padded  = split("sandbox");
  while (padded.size() < scene.size()) padded.append("-");

  QStringList mixed = split(scene);
  mixed.prepend(other);
  mixed.removeAt(10);  // Old build inserted a new scene and trimmed index 10.

  QStringList many;
  for (int i = 0; i < 12; ++i) many.append(QString("C:/%1.tnz").arg(i));

  if (!check({scene}, {"sandbox"}, {scene}, {"sandbox"}) ||
      !check({other}, {}, {other}, {"-"}) ||
      !check({scene, other}, {"A", "B"}, {scene, other}, {"A", "B"}) ||
      !check({scene, other}, {"sandbox"}, {scene, other}, {"sandbox", "-"}) ||
      !check({}, {}, {}, {}) || !check({""}, {""}, {}, {}) ||
      !check(split(scene), padded, {scene}, {"sandbox"}) ||
      !check(split(unc), {"project"}, {unc}, {"project"}) ||
      !check(mixed, {"new", "s"}, {other}, {"new"}) ||
      !check({"a", "b", "c"}, {}, {}, {}) ||
      !check({"", scene}, {"unused", "sandbox"}, {scene}, {"sandbox"}) ||
      !check(many, many, many.mid(0, 10), many.mid(0, 10))) {
    std::cerr << "Recent file INI round trip failed\n";
    return 1;
  }
  std::cout << "Recent file INI checks passed on Qt " << qVersion() << '\n';
  return 0;
}
