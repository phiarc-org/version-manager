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
#include <phiarc/version/VersionType.hpp>
#include <string>
#include <string_view>

class VersionNumber {
public:
    [[nodiscard]] constexpr static std::expected<VersionNumber, std::string_view>
    Parse(std::string_view version);

    [[nodiscard]] constexpr std::string ToCoreVer() const {
        return std::format("{}.{}.{}", major_, minor_, patch_);
    }
    [[nodiscard]] constexpr std::string ToSemVer() const {
        if (type_ == VersionType::Stable)
            return ToCoreVer();
        return std::format("{}.{}.{}-{}.{}", major_, minor_, patch_, type_, type_number_);
    }
    [[nodiscard]] constexpr std::string ToNumVer() const {
        return std::format("{}.{}.{}.{:05}", major_, minor_, patch_, version_type::ToNum(type_) + type_number_);
    }

    auto operator<=>(const VersionNumber&) const = default;

private:
    constexpr VersionNumber(const size_t major, const size_t minor, const size_t patch, const VersionType type, const size_t type_number)
        : major_(major)
        , minor_(minor)
        , patch_(patch)
        , type_(type)
        , type_number_(type_number) {}

    size_t major_{};
    size_t minor_{};
    size_t patch_{};
    VersionType type_{};
    size_t type_number_{};
};

template<>
struct std::formatter<VersionNumber, char> : std::formatter<std::string> {
    template<typename FormatContext>
    auto format(const VersionNumber& version, FormatContext& context) const {
        return std::formatter<std::string>::format(version.ToSemVer(), context);
    }
};
