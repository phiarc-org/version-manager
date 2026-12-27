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
}
