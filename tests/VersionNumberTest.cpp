// =============================================================
// Copyright (c) 2026 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/version-manager
// =============================================================
// Path /tests/cpp/VersionNumberTest.cpp
// Tests for VersionNumber and VersionType.


#include <format>
#include <gtest/gtest.h>
#include <string_view>

#include <phiarc/version/VersionNumber.hpp>
#include <phiarc/version/VersionType.hpp>

namespace {

TEST(VersionType, GetVersionType) {
    EXPECT_EQ(version_type::GetVersionType("alpha"), VersionType::Alpha);
    EXPECT_EQ(version_type::GetVersionType("beta"), VersionType::Beta);
    EXPECT_EQ(version_type::GetVersionType("rc"), VersionType::Rc);
    EXPECT_EQ(version_type::GetVersionType("stable"), VersionType::Stable);
}

TEST(VersionType, ToString) {
    EXPECT_EQ(version_type::ToString(VersionType::Alpha), "alpha");
    EXPECT_EQ(version_type::ToString(VersionType::Beta), "beta");
    EXPECT_EQ(version_type::ToString(VersionType::Rc), "rc");
    EXPECT_EQ(version_type::ToString(VersionType::Stable), "stable");
}

TEST(VersionType, ToNum) {
    EXPECT_EQ(version_type::ToNum(VersionType::Alpha), 0);
    EXPECT_EQ(version_type::ToNum(VersionType::Beta), 10000);
    EXPECT_EQ(version_type::ToNum(VersionType::Rc), 20000);
    EXPECT_EQ(version_type::ToNum(VersionType::Stable), 60000);
}

TEST(VersionType, Formatter) {
    EXPECT_EQ(std::format("{}", VersionType::Alpha), "alpha");
    EXPECT_EQ(std::format("{}", VersionType::Beta), "beta");
    EXPECT_EQ(std::format("{}", VersionType::Rc), "rc");
    EXPECT_EQ(std::format("{}", VersionType::Stable), "stable");
}

TEST(VersionNumber, ParsePrereleaseVersions) {
    const auto alpha = VersionNumber::Parse("1.2.3-alpha.1");
    const auto beta = VersionNumber::Parse("1.2.3-beta.2");
    const auto rc = VersionNumber::Parse("1.2.3-rc.3");

    ASSERT_TRUE(alpha.has_value());
    ASSERT_TRUE(beta.has_value());
    ASSERT_TRUE(rc.has_value());

    EXPECT_EQ(alpha->ToCoreVer(), "1.2.3");
    EXPECT_EQ(alpha->ToSemVer(), "1.2.3-alpha.1");
    EXPECT_EQ(beta->ToSemVer(), "1.2.3-beta.2");
    EXPECT_EQ(rc->ToSemVer(), "1.2.3-rc.3");
}

TEST(VersionNumber, ParseStableVersion) {
    const auto result = VersionNumber::Parse("1.2.3");

    ASSERT_TRUE(result.has_value());

    EXPECT_EQ(result->ToCoreVer(), "1.2.3");
    EXPECT_EQ(result->ToSemVer(), "1.2.3");
}

TEST(VersionNumber, ParseRejectsInvalidInput) {
    constexpr std::string_view invalid_versions[] = {"",
                                                     "1",
                                                     "1.2",
                                                     "1.2.3-alpha",
                                                     "1.2.3-alpha.x",
                                                     "1.2.3-unknown.1",
                                                     "1..3-alpha.1",
                                                     "1.2.3.4-alpha.1",
                                                     "1.2.3-alpha.1.extra",
                                                     " 1.2.3-alpha.1",
                                                     "1.2.3-alpha.1 "};

    for (const auto version : invalid_versions) {
        SCOPED_TRACE(version);
        EXPECT_FALSE(VersionNumber::Parse(version).has_value());
    }
}

TEST(VersionNumber, ToNumVer) {
    const auto alpha = VersionNumber::Parse("1.2.3-alpha.1");
    const auto beta = VersionNumber::Parse("1.2.3-beta.1");
    const auto rc = VersionNumber::Parse("1.2.3-rc.1");

    ASSERT_TRUE(alpha.has_value());
    ASSERT_TRUE(beta.has_value());
    ASSERT_TRUE(rc.has_value());

    EXPECT_EQ(alpha->ToNumVer(), "1.2.3.00001");
    EXPECT_EQ(beta->ToNumVer(), "1.2.3.10001");
    EXPECT_EQ(rc->ToNumVer(), "1.2.3.20001");
}

TEST(VersionNumber, ToNumVerStable) {
    const auto result = VersionNumber::Parse("1.2.3");

    ASSERT_TRUE(result.has_value());

    EXPECT_EQ(result->ToNumVer(), "1.2.3.60000");
}

TEST(VersionNumber, ComparisonWithinPrereleaseType) {
    const auto first = VersionNumber::Parse("1.2.3-alpha.1");
    const auto second = VersionNumber::Parse("1.2.3-alpha.2");

    ASSERT_TRUE(first.has_value());
    ASSERT_TRUE(second.has_value());

    EXPECT_LT(*first, *second);
    EXPECT_NE(*first, *second);
}

TEST(VersionNumber, ComparisonAcrossVersionComponents) {
    const auto patch = VersionNumber::Parse("1.2.3-alpha.1");
    const auto next_patch = VersionNumber::Parse("1.2.4-alpha.1");
    const auto next_minor = VersionNumber::Parse("1.3.0-alpha.1");
    const auto next_major = VersionNumber::Parse("2.0.0-alpha.1");

    ASSERT_TRUE(patch.has_value());
    ASSERT_TRUE(next_patch.has_value());
    ASSERT_TRUE(next_minor.has_value());
    ASSERT_TRUE(next_major.has_value());

    EXPECT_LT(*patch, *next_patch);
    EXPECT_LT(*next_patch, *next_minor);
    EXPECT_LT(*next_minor, *next_major);
}

TEST(VersionNumber, ComparisonAcrossVersionTypes) {
    const auto alpha = VersionNumber::Parse("1.2.3-alpha.1");
    const auto beta = VersionNumber::Parse("1.2.3-beta.1");
    const auto rc = VersionNumber::Parse("1.2.3-rc.1");
    const auto stable = VersionNumber::Parse("1.2.3");

    ASSERT_TRUE(alpha.has_value());
    ASSERT_TRUE(beta.has_value());
    ASSERT_TRUE(rc.has_value());
    ASSERT_TRUE(stable.has_value());

    EXPECT_LT(*alpha, *beta);
    EXPECT_LT(*beta, *rc);
    EXPECT_LT(*rc, *stable);
}

TEST(VersionNumber, Formatter) {
    const auto prerelease = VersionNumber::Parse("1.2.3-beta.4");
    const auto stable = VersionNumber::Parse("1.2.3");

    ASSERT_TRUE(prerelease.has_value());
    ASSERT_TRUE(stable.has_value());

    EXPECT_EQ(std::format("{}", *prerelease), "1.2.3-beta.4");
    EXPECT_EQ(std::format("{}", *stable), "1.2.3");
}

TEST(VersionNumber, PrefixV) {
    const auto result = VersionNumber::Parse("v1.2.3-beta.4");

    ASSERT_TRUE(result.has_value());

    EXPECT_EQ(std::format("{}", *result), "1.2.3-beta.4");
}

}  // namespace
