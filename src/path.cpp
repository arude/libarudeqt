///
/// \file
/// \copyright Copyright 2026 Adrian Rudin (arude).
/// SPDX-License-Identifier: AGPL-3.0-or-later
///
/// libarudeqt is dual licensed. See LICENSE for the AGPLv3 terms, and
/// LICENSING.md for the alternative MIT license available by arrangement.
///

#include "arude/qt/path.hpp"

#include <QString>
#include <QUtf8StringView>

#include <filesystem>
#include <string>

namespace arude::qt
{

///
///
auto to_path(const QString& text) -> std::filesystem::path
{
  const auto utf8 = text.toUtf8();
  return std::filesystem::path{
    std::u8string{utf8.cbegin(), utf8.cend()}
  };
}

///
///
auto from_path(const std::filesystem::path& path) -> QString
{
  return QUtf8StringView{path.u8string()}.toString();
}

} // namespace arude::qt
