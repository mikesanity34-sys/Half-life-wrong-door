# Wrong Door Android port: SDK audit

## Inputs confirmed

- Game data release: `Wrong-assets` (asset `wdoor.zip`).
- SDK supplied in the ChatGPT conversation: `Wrong-Door_SDK.zip`.
- Target: Android ARM64 using Xash3D FWGS.

## SDK contents

The SDK archive expands to approximately 29 MB of source and tools. Its custom Windows client project (`cl_dll/cl_dll.dsp`) lists 184 source entries; the server project (`dlls/hl.dsp`) lists 243 source entries.

The projects are Visual Studio 6 Win32 DLL projects. They are not Android build projects. The included `dlls/Makefile` is an old Linux i386 build recipe and has a fixed vanilla-Half-Life source list, so it cannot be used unchanged for Wrong Door.

The client project also includes Windows-specific input code and a Windows VGUI library dependency. These need platform-specific replacements or exclusions for Android/Xash3D.

## Build plan

1. Make the SDK source available to GitHub Actions.
2. Create Android CMake targets for the Wrong Door client and server DLLs, using the SDK's project source lists and shared source directories.
3. Integrate the targets with an Android Xash3D FWGS application project and package the `wdoor` game data.
4. Build an ARM64 APK in GitHub Actions and inspect compiler/linker errors.
5. Test the APK on a real Android device.

## Current blocker

The SDK archive is attached to the ChatGPT conversation, but GitHub Actions cannot read ChatGPT conversation attachments. The GitHub release currently contains the game data archive; the SDK archive is not present there. The available GitHub connection can create repository text files and Git objects, but it does not expose a binary release-asset upload operation. Therefore the SDK cannot yet be fetched by the workflow.

No APK build is claimed until the SDK is available to the workflow and the native targets compile.
