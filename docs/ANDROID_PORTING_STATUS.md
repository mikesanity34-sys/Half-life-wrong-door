# Wrong Door Android port: build status

## Inputs confirmed

- Game data: [Wrong-assets](https://github.com/mikesanity34-sys/Half-life-wrong-door/releases/tag/Wrong-assets), asset `wdoor.zip`.
- SDK: [Wrongest-assets](https://github.com/mikesanity34-sys/Half-life-wrong-door/releases/tag/Wrongest-assets), asset `Wrong-Door_SDK.zip`.
- Target: Android ARM64 using Xash3D FWGS.

The two archives are intentionally stored in separate releases. The CI workflow downloads each from its own release tag.

## SDK findings

The SDK's custom client and server projects are legacy Visual Studio 6 Win32 DLL projects, not Android build projects. The included Linux Makefile targets i386 and uses a fixed vanilla-Half-Life source list, so it cannot be reused unchanged.

The client project also has Windows-specific input/platform code and a Windows VGUI library dependency. These need Android/Xash3D-compatible implementations or carefully selected replacements.

## CI preflight

Workflow: [SDK and assets audit](../.github/workflows/sdk-audit.yml).

It downloads both release archives, checks ZIP integrity, inventories SDK project files, and reports the source entries declared in the legacy project files. The report is uploaded as the `wrong-door-sdk-audit` Actions artifact.

## Next build stages

1. Complete the source inventory from the CI audit.
2. Derive Android-compatible client and server CMake targets from the actual SDK source lists and shared source directories.
3. Integrate those targets into an Android Xash3D FWGS app project, including the required VGUI/platform replacements.
4. Build an ARM64 APK in GitHub Actions and iterate on compiler/linker errors.
5. Test the APK on a real Android device.

No APK build is claimed yet. A successful native build and on-device test are still required.
