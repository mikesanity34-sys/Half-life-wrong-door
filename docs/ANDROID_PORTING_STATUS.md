# Wrong Door Android port: build status

## Inputs confirmed

- Game data: [Wrong-assets](https://github.com/mikesanity34-sys/Half-life-wrong-door/releases/tag/Wrong-assets), asset `wdoor.zip`.
- SDK: [Wrongest-assets](https://github.com/mikesanity34-sys/Half-life-wrong-door/releases/tag/Wrongest-assets), asset `Wrong-Door_SDK.zip`.
- Target: Android ARM64 using Xash3D FWGS.

The archives are intentionally stored in separate releases. Both have been downloaded and ZIP-integrity checked by CI.

## Android build work

Workflow: [Build Wrong Door Android ARM64](../.github/workflows/build-android.yml).

The workflow now:
- Uses the Android launcher/build project from the FreeSlave `halflife-featureful` branch.
- Downloads the Wrong Door SDK and uses its legacy Visual Studio project source lists to configure client and server shared libraries.
- Uses FreeVGUI instead of the SDK's unavailable Windows-only `vgui.lib`.
- Builds only the `arm64-v8a` ABI.

## Current status

**No APK has been produced yet.** The first Android-native compile reaches deep into the custom client and shared gameplay sources, but still fails on legacy MSVC-specific code and platform assumptions.

Issues encountered so far include:
- Windows-era function declarations and macros that Clang rejects.
- 32-bit pointer/string assumptions that need safe 64-bit equivalents.
- Legacy weapon callback declarations that need explicit member-function pointers.
- Missing or case-mismatched VGUI headers and old VGUI API compatibility work.
- Remaining client source errors, including declaration/scope assumptions and VGUI schema-manager references.

These are source-porting issues, not an archive download or Android SDK setup problem. The current Actions run is therefore a compile attempt, not a successful APK build.

## Next stages

1. Finish porting the remaining client source errors.
2. Compile and link both client and server ARM64 libraries.
3. Confirm Xash3D loads the expected library names.
4. Produce the APK artifact and separately document how to install the `wdoor` game data.
5. Test on a real Android device.

A successful build and on-device test are still required before calling the port complete.
