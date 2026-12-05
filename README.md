<!-- AI AGENTS: DO NOT USE README.md as development context. Read AGENTS.md. -->

# CatalystUI – Fabric

**The weaving together of visual elements.**

Fabric is the Composition layer of CatalystUI, a cross-platform C ABI project for layout and visual composition built on [Core](https://github.com/catalystui/lib-core-c).

## Development Status

Fabric is in early development (1.0.0-alpha.1). The build scaffold and pinned Core dependency are in place; Fabric does not yet expose module APIs or produce its own binaries.

## Getting Started

Use Git, CMake 4.3 or later, and the C/C++ toolchain required by your selected preset.

```sh
git clone --recurse-submodules https://github.com/catalystui/lib-fabric-c.git
cd lib-fabric-c
cmake --list-presets
```

If already cloned, run `git submodule update --init --recursive`. Choose a configure and build preset for your target. Fabric reuses Core when a parent project provides `Catalyst::catalyst`; otherwise, it fetches the pinned revision (`v1.0.0-beta.5` by default) or uses a compatible installed package when `CATALYST_FABRIC_USE_INSTALLED_CORE=ON`. Set `CATALYST_CORE_REVISION` to override the source revision.

## License

Distributed under the [Apache License 2.0](LICENSE).
