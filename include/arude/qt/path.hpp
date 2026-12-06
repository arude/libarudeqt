///
/// \file
/// \copyright Copyright 2026 Adrian Rudin (arude).
/// SPDX-License-Identifier: AGPL-3.0-or-later
///
/// libarudeqt is dual licensed. See LICENSE for the AGPLv3 terms, and
/// LICENSING.md for the alternative MIT license available by arrangement.
///
#pragma once

#include <QString>

#include <filesystem>

namespace arude::qt
{

///
/// Convert a path held by Qt to a std::filesystem::path.
/// Qt passes paths around as QString, while libarude takes a
/// std::filesystem::path for every path. This goes through UTF-8, which
/// std::filesystem understands on every platform, so a path survives the trip
/// whether the native encoding is narrow, as on Linux, or wide, as on Windows.
///
/// \param text Path as Qt holds it. An unpaired surrogate, which no file name
///   can contain, does not survive the conversion; the rest of the path does.
/// \return The same path.
///
[[nodiscard]] auto to_path(const QString& text) -> std::filesystem::path;

///
/// Convert a std::filesystem::path to a QString, for handing it to Qt.
/// The inverse of to_path().
///
/// \param path Path to convert. On a platform with narrow native paths, bytes
///   that are not valid UTF-8 are each replaced by U+FFFD, so such a path does
///   not survive the trip back through to_path().
/// \return The same path, as Qt holds it.
///
[[nodiscard]] auto from_path(const std::filesystem::path& path) -> QString;

} // namespace arude::qt
