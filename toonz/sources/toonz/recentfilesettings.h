// SPDX-License-Identifier: BSD-3-Clause
#pragma once

#include <QRegularExpression>
#include <QSettings>
#include <QStringList>

#include <algorithm>

namespace RecentFileSettings {

constexpr int MaxFiles = 10;

inline bool isCharacterList(const QStringList &entries) {
  return entries.size() > 1 &&
         std::all_of(entries.cbegin(), entries.cend(),
                     [](const QString &s) { return s.size() == 1; });
}

inline QStringList readPaths(const QSettings &settings, const QString &key,
                             QStringList *sceneProjects = nullptr) {
  // INI reloads a one-item list as a QString. QVariant::toList() would
  // iterate that string as individual characters on Qt 6.
  QStringList paths = settings.value(key).toStringList();
  QStringList projects;
  if (sceneProjects) {
    projects = settings.value("SceneProjects").toStringList();
    sceneProjects->clear();
  }

  // Earlier builds could write the split list back when another history
  // changed. Only reassemble an entire list spelling one absolute file path.
  if (isCharacterList(paths)) {
    const QString path = paths.join(QString());
    static const QRegularExpression absoluteFile(
        R"(^(?:[A-Za-z]:[\\/]|[\\/]{2}).+\.[^./\\]+$)");
    if (!absoluteFile.match(path).hasMatch()) return {};
    paths = {path};
    if (sceneProjects && isCharacterList(projects)) {
      // The legacy loader padded missing scene projects with "-".
      while (!projects.isEmpty() && projects.last() == "-")
        projects.removeLast();
      projects = {projects.join(QString())};
    }
  }

  QStringList files;
  for (qsizetype i = 0; i < paths.size() && files.size() < MaxFiles; ++i) {
    const QString &path = paths.at(i);
    // A new entry can displace a character from an already split history.
    // Keep complete entries and their original project indices in that case.
    if (path.size() < 2) continue;
    files.append(path);
    if (sceneProjects) {
      const QString project = projects.value(i);
      sceneProjects->append(project.isEmpty() ? QStringLiteral("-") : project);
    }
  }
  return files;
}

}  // namespace RecentFileSettings
