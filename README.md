<p align="center">
  <img src="docs/banner.jpg" alt="rodecomp" width="720">
</p>

<p align="center"><b>A matching decompilation of the Ragnarok Online client.</b></p>

## How to Build

The standalone build needs Python and the default **MSVC v142 (14.29)** toolchain
with the **Windows SDK 10.0.19041.0**. It can use `--toolchain DIR`,
`RODECOMP_TOOLCHAIN`, the `ragnarok` runner in `.td/config.json`, or a Visual
Studio / Build Tools installation with those components.

Only `Source/Utility/Hash/CRC32.cpp` and `Source/Utility/Hash/MD5.cpp` compile with
the pinned **Visual C++ 2008 SP1 (VC9 x86)** kit. Set `RODECOMP_VC90_TOOLCHAIN`
to the extracted kit root containing `VC/bin/cl.exe`, `VC/include`, and
`WinSDK/Include`, or set `runners.ragnarok-vc90.toolchainRoot` in `.td/config.json`.
If using the environment variable with Visual Studio, make it available to the
Visual Studio process that launches the build. A missing or incorrect VC9 kit is
a build error, not a reason to compile those two files with v142. All other files
still use v142, and the final link still uses the default v142 linker.

```sh
python scripts/exe/gen_ide.py      # optional: generate build/Ragexe.sln and the editor compilation database
python scripts/exe/build_exe.py    # or build the .sln -> build/exe/Ragexe.exe
```

IDE files can still be generated without the kits. Without the default kit, its
editor entries lack system headers. Without a usable VC9 kit, the two hash files
remain in the solution but have no entries in the editor compilation database.
Regenerate the IDE files after configuring the kits.
