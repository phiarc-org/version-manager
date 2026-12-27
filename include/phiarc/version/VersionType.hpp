// =============================================================
// Copyright (c) 2026 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/version-manager
// =============================================================
// Path /include/phiarc/version/VersionType.hpp
// Header for version type.


#pragma once

enum class VersionType
{
    Alpha,
    Beta,
    Rc,
    Stable,
};

namespace version_type
{
    inline VersionType GetVersionType(std::string_view version)
    {
        if (version == "alpha")
            return VersionType::Alpha;
        if (version == "beta")
            return VersionType::Beta;
        if (version == "rc")
            return VersionType::Rc;

        return VersionType::Stable;
    }

    inline std::string_view ToString(const VersionType& type) {
        if (type == VersionType::Alpha)
            return "alpha";
        if (type == VersionType::Beta)
            return "beta";
        if (type == VersionType::Rc)
            return "rc";

        return "stable";
    }

    inline size_t ToNum(const VersionType& type) {
        if (type == VersionType::Alpha)
            return 0;
        if (type == VersionType::Beta)
            return 10000;
        if (type == VersionType::Rc)
            return 20000;
        return 60000;
    }
}

template<>
struct std::formatter<VersionType, char> : std::formatter<std::string_view>
{
    template<typename FormatContext>
    auto format(const VersionType& type, FormatContext& context) const
    {
        return std::formatter<std::string_view>::format(version_type::ToString(type), context);
    }
};
