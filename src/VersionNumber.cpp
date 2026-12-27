// =============================================================
// Copyright (c) 2026 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/version-manager
// =============================================================
// Path /src/VersionNumber.cpp
// Version number.


#pragma once

#include <phiarc/version/VersionNumber.hpp>

namespace {
    constexpr std::expected<size_t, std::string_view>
    ParseComponent(const std::string_view component) {
        size_t value{};
        const auto [end, error] = std::from_chars(
            component.data(), component.data() + component.size(), value
        );
        if (error == std::errc{} && end == component.data() + component.size())
            return value;

        return std::unexpected("Version components must be unsigned integers.");
    }
}


constexpr std::expected<VersionNumber, std::string_view>
VersionNumber::Parse(const std::string_view version) {

    const size_t kFirstSeparator = version.find('.');
    if (kFirstSeparator == std::string_view::npos)
        return std::unexpected("Version must contain three numeric components.");

    const size_t kSecondSeparator = version.find('.', kFirstSeparator + 1);
    if (kSecondSeparator == std::string_view::npos)
        return std::unexpected("Version must contain three numeric components.");

    VersionType type;
    size_t type_number;
    size_t core_end;

    if (
        const size_t kThirdSeparator = version.find('-', kSecondSeparator + 1);
        kThirdSeparator == std::string_view::npos
    ) {
        type = VersionType::Stable;
        type_number = 0;
        core_end = version.size();
    } else {
        const size_t kFourthSeparator = version.find('.', kThirdSeparator + 1);
        if (kFourthSeparator == std::string_view::npos)
            return std::unexpected("Pre-release version must contain pre-release version number.");

        if (const auto kResult =
            ParseComponent(version.substr(kFourthSeparator + 1))
        )
            type_number = kResult.value();
        else return std::unexpected(kResult.error());

        type = version_type::GetVersionType(
            version.substr(
                kThirdSeparator + 1,
                kFourthSeparator - kThirdSeparator - 1
            )
        );
        core_end = kFourthSeparator;
    }

    size_t major;
    if (const auto kResult =
        ParseComponent(version.substr(0, kFirstSeparator))
    )
        major = kResult.value();
    else return std::unexpected(kResult.error());

    size_t minor;
    if (const auto kResult =
        ParseComponent(version.substr(kFirstSeparator + 1, kSecondSeparator - kFirstSeparator - 1))
    )
        minor = kResult.value();
    else return std::unexpected(kResult.error());

    size_t patch;
    if (const auto kResult =
        ParseComponent(version.substr(kSecondSeparator + 1, core_end - kSecondSeparator - 1))
    )
        patch = kResult.value();
    else return std::unexpected(kResult.error());

    return VersionNumber(major, minor, patch, type, type_number);
}
