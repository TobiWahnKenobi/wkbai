# vcpkg overlay ports

`vcpkg-configuration.json` points vcpkg here. A port in this folder replaces the
port of the same name from the vcpkg baseline in `vcpkg.json`.

## openal-soft 1.25.2

The baseline port, unchanged, plus `005-fix-msvc-14.52-unique-ptr-deref.patch`.
MSVC 14.52 (the GitHub `windows-latest` runner from December 2026) rejects
`std::views::transform(&std::unique_ptr<...>::operator*)` in `alc/alc.cpp`
(error C3889). Taking the address of a member function of a standard library
type is not portable C++. The patch passes a lambda in its place and changes
nothing else. OpenAL Soft is LGPL-2.0-or-later; the patch is under the same
licence.

Remove the overlay when the vcpkg baseline moves to an openal-soft release that
builds with MSVC 14.52.
