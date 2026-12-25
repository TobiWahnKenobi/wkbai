// wkbai - the release version
// Licensed under the GNU General Public License 3

#pragma once

// The version of a wkbai release. Read by the exe's version resource (resources.rc), the log, the
// agent socket's hello, and the installer (packaging/make_installer.py passes them to packaging/wkbai.nsi).
// A prerelease (a test release, not a finished one) says so in WKBAI_VERSION_TEXT.
// Each value is a plain literal: the resource compiler joins no strings.
// (The network version, which builds play together, is MatchmakingGameVersion, not this.)
#define WKBAI_VERSION_MAJOR 0
#define WKBAI_VERSION_MINOR 9
#define WKBAI_VERSION_PATCH 2
#define WKBAI_VERSION "0.9.2"
#define WKBAI_VERSION_TEXT "0.9.2 (prerelease)"
