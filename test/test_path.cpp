///
/// \file
/// \copyright Copyright 2026 Adrian Rudin (arude).
/// SPDX-License-Identifier: AGPL-3.0-or-later
///
/// libarudeqt is dual licensed. See LICENSE for the AGPLv3 terms, and
/// LICENSING.md for the alternative MIT license available by arrangement.
///

#include "arude/qt/path.hpp"

#include <QChar>
#include <QString>

#include <catch2/catch_test_macros.hpp>

#include <filesystem>
#include <type_traits>

SCENARIO("A path converts between QString and std::filesystem::path", "[path]")
{
  GIVEN("a relative path in ASCII")
  {
    const auto text = QString{"dir/file.txt"};
    const auto path = std::filesystem::path{"dir/file.txt"};

    WHEN("it is converted from Qt's form")
    {
      const auto result = arude::qt::to_path(text);

      THEN("the same path comes out, separators and all")
      {
        REQUIRE(result == path);
        REQUIRE(result.filename() == std::filesystem::path{"file.txt"});
      }
    }

    WHEN("it is converted to Qt's form")
    {
      const auto result = arude::qt::from_path(path);

      THEN("the same text comes out")
      {
        REQUIRE(result == text);
      }
    }
  }

  GIVEN("a path outside ASCII, beyond the Basic Multilingual Plane included")
  {
    const auto text = QString::fromUtf16(u"Grüße/日本語/🎵.flac");
    const auto path = std::filesystem::path{u8"Grüße/日本語/🎵.flac"};

    WHEN("it is converted from Qt's form")
    {
      const auto result = arude::qt::to_path(text);

      THEN("every character survives")
      {
        REQUIRE(result == path);
      }
    }

    WHEN("it is converted to Qt's form")
    {
      const auto result = arude::qt::from_path(path);

      THEN("every character survives")
      {
        REQUIRE(result == text);
      }
    }

    WHEN("it makes the round trip")
    {
      const auto result = arude::qt::from_path(arude::qt::to_path(text));

      THEN("it comes back as it went")
      {
        REQUIRE(result == text);
      }
    }
  }

  GIVEN("an empty path")
  {
    WHEN("it is converted either way")
    {
      const auto path = arude::qt::to_path(QString{});
      const auto text = arude::qt::from_path(std::filesystem::path{});

      THEN("it stays empty")
      {
        REQUIRE(path.empty());
        REQUIRE(text.isEmpty());
      }
    }
  }

  GIVEN("a QString holding an unpaired surrogate, which no file name can contain")
  {
    const auto text = QString{"a"} + QChar{0xD800} + QString{"b"};

    WHEN("it is converted from Qt's form")
    {
      const auto result = arude::qt::to_path(text).u8string();

      THEN("the characters around it survive")
      {
        REQUIRE(result.starts_with(u8'a'));
        REQUIRE(result.ends_with(u8'b'));
      }
    }
  }

  // Only a narrow native encoding can hold bytes that are not UTF-8; a wide
  // one, as on Windows, has no such path to construct.
  if constexpr(std::is_same_v<std::filesystem::path::value_type, char>)
  {
    GIVEN("a narrow path that is not valid UTF-8")
    {
      const auto path = std::filesystem::path{"\xFF"};

      WHEN("it is converted to Qt's form")
      {
        const auto result = arude::qt::from_path(path);

        THEN("the invalid byte is replaced by U+FFFD")
        {
          REQUIRE(result == QString{QChar{0xFFFD}});
        }
      }
    }
  }
}
