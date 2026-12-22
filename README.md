# Notepad++ Linux

> **Linux-only fork notice:** This repository and its releases target Linux only. For the original Windows Notepad++ application, visit [notepad-plus-plus.org](https://notepad-plus-plus.org/).

Linux-native fork and reengineering effort for a first-class Linux Notepad++ experience.

## Project status

- Latest stable release: [`v1.2.0`](https://github.com/RossEngineering/notepad-plus-plus-linux/releases/tag/v1.2.0) (published February 15, 2026).
- GA baseline (`v1.0.0`) is complete and published.
- Stream A (`v1.1.x`) scope is delivered:
  - workflow-focused search/replace improvements
  - session templates
  - file browser sidebar
  - source-control baseline
- Stream B (`v1.2.x`) scope is delivered:
  - snippet engine baseline with tab-stop and variable expansion
  - LSP completion snippet insertion baseline
  - code folding modes (syntax, indent, manual)
  - baseline debug controls and variable/watch panel
- Current roadmap focus: Streams C-D (`v1.3.x` to `v1.4.x`) in [`TODO.md`](TODO.md) and [`docs/roadmap.md`](docs/roadmap.md).

## Working-tree improvements (post-v1.2.0, unreleased)

Implemented in this tree, covered by tests, and shipping with the next release train:

- **Syntax highlighting expansion**: 38 additional languages (css, ruby, rust, lua, perl, php,
  batch, powershell, diff, asm, pascal, haskell, tcl, verilog, vhdl, nim, zig, julia, dart, d,
  fortran/f77, latex, r, nsis, au3, ada, lisp, coffeescript, asciidoc, objc, matlab, ihex,
  erlang, registry, gdscript, cmake, makefile) with per-language keyword lists, style tables,
  status-bar labels, save extensions, and Language menu entries. Existing mappings upgraded
  (`.ksh`, `.xhtml`/`.svg`, `.ino`/`.cs`/`.go`/`.mjs`, `.jsonc`, `.properties`/`.inf`, real
  `toml` lexer for `.toml`).
- **Tab interactions**: double-click a tab to close it (respects unsaved-changes prompts),
  double-click empty tab-bar space to create a new tab, and a tab context menu with Close /
  Close Other Tabs / Close Tabs to the Right / Close All Tabs / New Tab.
- **JSON quick formatting**: strict recursive-descent pretty-printer (verbatim strings and
  numbers, depth limit 512) with automatic fallback to the whitespace normalizer for invalid
  documents; available via Format Document.
- **File Browser navigation**: directory path input (Enter to switch, `~` supported) and an
  Up button for the parent directory, synchronized with the tree root.
- **Token highlight rules** (Style All Occurrences of Token): highlight every whole-word
  occurrence of the token under the caret or in the selection with a background color.
  Colors are generated randomly in a readable lightness band or set explicitly via color
  picker; rules can be re-colored, cleared individually, or cleared all at once from the
  editor context menu (Unhighlight / Update Highlight Rule), the View → Token Highlights
  menu, and the Command Palette (Style All Occurrences of Token / Clear Token Highlight /
  Clear All Highlights).
- **Always on Top**: View → Always on Top toggles keeping the main window above others
  (hint-based; compositors such as Wayland may ignore it).

## Supported Linux targets

Validated matrix and install paths are maintained for:

1. Arch Linux and derivatives (including Manjaro)
2. Ubuntu LTS (24.04+)
3. Fedora stable

See [`docs/install-linux.md`](docs/install-linux.md) for distro-specific details.

## Install

### Option 1: Download release packages

From the latest release page, install one of:

- `.deb` (Debian/Ubuntu-family)
- `.rpm` (Fedora/RHEL-family)
- `.pkg.tar.zst` (Arch-family)
- `.tar.xz` (portable archive)

Release assets:
- [`v1.2.0` assets](https://github.com/RossEngineering/notepad-plus-plus-linux/releases/tag/v1.2.0)

### Option 2: Arch AUR binary package

Package name:
- `notepad-plus-plus-linux-bin`

Maintenance and update flow:
- [`docs/aur-maintenance.md`](docs/aur-maintenance.md)

### Option 3: User-local install flow

Consumer-friendly local install/uninstall with desktop + MIME integration:
- [`docs/install-consumer-linux.md`](docs/install-consumer-linux.md)

## Build from source

```bash
make release              # or: make debug / make test / make install / make clean
ctest --preset release --output-on-failure
sudo cmake --install build/release
```

Full build matrix and presets:
- [`BUILD.md`](BUILD.md)
- [`docs/install-linux.md`](docs/install-linux.md)

## Roadmap and release documentation

- Active backlog and stream tracking: [`TODO.md`](TODO.md)
- Milestone roadmap: [`docs/roadmap.md`](docs/roadmap.md)
- Latest release notes: [`docs/releases/v1.2.0.md`](docs/releases/v1.2.0.md)
- Release process: [`docs/release-publishing.md`](docs/release-publishing.md)

## Architecture and extension platform

- Architecture overview: [`docs/architecture.md`](docs/architecture.md)
- Compatibility targets: [`docs/compatibility-target.md`](docs/compatibility-target.md)
- Project-local settings: [`docs/project-settings.md`](docs/project-settings.md)
- Extension API: [`docs/extension-api-v1.md`](docs/extension-api-v1.md)
- Extension authoring guide: [`docs/extension-authoring-guide.md`](docs/extension-authoring-guide.md)

## Contributing and support

- Contribution guide: [`CONTRIBUTING.md`](CONTRIBUTING.md)
- Help and support entry points: [`docs/help-and-support.md`](docs/help-and-support.md)
- Security policy: [`SECURITY.md`](SECURITY.md)

## License

GPL-licensed. See [`LICENSE`](LICENSE).
