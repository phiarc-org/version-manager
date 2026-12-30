// =============================================================
// Copyright (c) 2026 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/version-manager
// =============================================================
// Path /include/phiarc/version/VersionNumber.hpp
// Header for version number.


#pragma once

#include <expected>
#include <format>
#include <string>
#include <string_view>

#include <phiarc/version/VersionType.hpp>

class VersionNumber {
   public:
    [[nodiscard]] constexpr static std::expected<VersionNumber,
                                                 std::string_view>
    Parse(std::string_view version);

    [[nodiscard]] constexpr std::string ToCoreVer() const;
    [[nodiscard]] constexpr std::string ToSemVer() const;
    [[nodiscard]] constexpr std::string ToNumVer() const;

    auto operator<=>(const VersionNumber&) const = default;

   private:
    constexpr VersionNumber(const size_t major, const size_t minor,
                            const size_t patch, const VersionType type,
                            const size_t type_number)
        : major_(major),
          minor_(minor),
          patch_(patch),
          type_(type),
          type_number_(type_number) {}

    size_t major_{};
    size_t minor_{};
    size_t patch_{};
    VersionType type_{};
    size_t type_number_{};
};

#include <phiarc/version/VersionNumber.tpp>
