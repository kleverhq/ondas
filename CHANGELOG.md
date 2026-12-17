# Changelog

All notable changes follow [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

## [Unreleased]

## [3.1.1] - 2026-12-17

### Fixed

- Open FSDB recordings where wire and enum declarations share the same bit history. Each declaration keeps its own type information.

## [3.1.0] - 2026-12-02

### Breaking changes

- VWDB character values and character arrays use the native ASCII string representation. They return `Encoding::String` and `ValueRef::String` in place of bit vectors.

### Fixed

- Decode the native scalar NUL escape in SHM strings.

## [3.0.3] - 2026-11-29

This hotfix supersedes 3.0.2.

### Fixed

- Open WLF recordings that contain net arrays with subelements omitted from the SDK symbol count.

## [3.0.2] - 2026-11-26

This hotfix supersedes 3.0.1.

### Added

- Read native VWDB recordings with the optional `vwdb-lib` backend.

### Breaking changes

- `PathComponent::indices()` replaces `index()`. Use `PathComponent::with_indices("mem", &[1, 2])` to construct an array element and pass `&[i]` for one index. This replaces `PathComponent::indexed()`.
- An unquoted `mem[1][2]` addresses a multidimensional array element. Readers that recognize Verilog index spelling also split the full numeric suffix. Quote or escape a literal name when the recording preserves it. Both path styles preserve the order of the indices.

## [3.0.1] - 2026-11-23

This hotfix supersedes 3.0.0.

### Breaking changes

- A trailing `[msb:lsb]` outside a quoted or escaped name always selects a bit slice in `signal` and `resolve_signal`. Exact path APIs reject the suffix. Quote or escape a literal name such as `data[3:0]`.
- Logical and SystemVerilog paths write simple names directly. A simple name starts with an ASCII letter or an underscore. The remaining characters are ASCII letters, digits, underscores or dollar signs. Logical output quotes other names. SystemVerilog output escapes other representable names and preserves explicit escapes supplied by readers or the path parser.

### Added

- `SignalSelector` and `Hierarchy::resolve_selector` for typed lookup with an optional projection. `ResolvedSelector::selector` returns the full declaration path with the explicit slice, including full-width slices.

## [3.0.0] - 2026-11-23

### Breaking changes

- `HierarchyPath::components()` yields `&PathComponent`. Use `name()` and `index()` to read each component. Use `PathComponent::indexed("u_reg", 0)` to construct an array element for `from_components` or `join`. String arguments create literal names. `HierarchyPath::name()`, `Scope::name()` and `Variable::name()` return the logical name without the index.
- In a text path, `top.u_reg[0].q` selects array element 0. To select an instance with literal brackets in its name, use `top."u_reg[0]".q` or `top.\u_reg[0] .q`. Lookup relies on the distinctions available in the recording and reader metadata.
- `HierarchyPath::to_verilog()` now writes ordinary identifiers directly, for example `top.q`. SystemVerilog escaped identifiers end with an ASCII space, even at the end of the path.

### Added

- `HierarchyPath::format(PathStyle::Logical)` matches `Display`. `HierarchyPath::format(PathStyle::Sv)` matches `to_verilog()` and can return `PathFormatError::NotRepresentable`. Both styles write `top.u_reg[0].q` for the array element. For the literal name, logical prints `top."u_reg[0]".q` and SystemVerilog prints `top.\u_reg[0] .q`. The parser accepts both styles.

## [2.2.0] - 2026-11-20

### Added

- `Hierarchy::resolve_signal` and `ResolvedSelector` to retain the selected declaration, query handle and explicit normalized slice bounds, including full-width slices. Resolution accepts an optional scope prefix.

### Changed

- Normalize confirmed VCD split declarations as one variable and signal. Preserve independent aliases and use ordinary composition semantics for values and slices. The normalized variable has no original HDL declaration range.

## [2.1.0] - 2026-11-10

### Added

- Offline OPB heat map for saved results, with backend and run comparisons, selected-case summaries, adjustable colour limits and a synthetic view of the best verified mean for each case.

### Changed

- Speed up late VCD points and prefixes with a bounded index of validated record positions, read sparse selections in tick order from those positions, and seed explicit-time VCD batches from the earliest requested tick.
- Speed up GHW reads and reuse validated metadata when reopening identical content.
- Reduce WLF query and sequential-open overhead with bounded batching, deferred bit conversion and reusable readers.
- Reduce retained-capacity bookkeeping for SHM queries and prepare WDB point requests without building cursors.
- Reuse a validated WDB reader for sequential opens of an unchanged file. Release history indexes and temporary storage on drop.
- Load large WDB byte-history batches with bounded local workers.
- Speed up decoding and slice change detection for qualified packed WDB `logic` and `reg` arrays.

### Fixed

- Preserve a completed WLF tick when decoding the following record fails.

## [2.0.0] - 2026-10-30

### Breaking changes

- `EnumerationVariant::encoded` is now `BitsRef` instead of `&str`. Compare keys with the bit API; use `to_string()` for text. Enum tables are absent unless every key matches the complete queryable bit value. Labels retain reader spelling and can contain non-ASCII text.
- String samples now accept exact ASCII (0 through 127) only. Non-ASCII values, including valid UTF-8, return `Error::NonAsciiString`. Names, enum labels and diagnostics keep their separate text rules.
- GHW metadata now returns no timescale because the file does not store time resolution. Raw ticks are unchanged. Supply an external scale for physical-time conversion instead of assuming 1 fs.

### Added

- Optional `wdb-lib` reader for WDB files, with support for older reader installations and typed errors for confirmed newer DBG recordings. Dynamic SystemVerilog String and named Event reads are unsupported. Changing unsigned 129-bit enums are unqualified and can return stale values. Reader setup and other limits are in `wdb-reader.md`.
- Static bit composition with `Waveform::concat`, including nested signals, slices and repeated parts. Missing parts become X when another part is observed; an entirely Missing composition and its slices remain Missing.
- Checked translation of signed HDL indices with `BitRange::slice`.
- Explicit-time batches with `Selection::samples_at` and `Waveform::samples_at`. Results preserve time and signal order, repetitions and quiet ticks, and return a complete owned batch or an error.
- Borrowed saved-history reads with `Trace::sample` and `Trace::samples_at`, typed `Error::TraceCoverage` outside coverage, and `SampleRef::to_owned` for independent observations.
- Exact equality for `BitsRef`, `Bits` and mixed pairs, including width and every logic state.
- Object-identity equality for `Scope` and `Variable`. Hierarchy clones keep identity; independent opens and alias declarations stay distinct.
- Complete recorded SHM and WLF enum tables with full-width bit keys, including wide, signed and X/Z codes and variants absent from history. WLF array elements are exposed as declarations.

### Changed

- SHM delivers completed ticks with bounded adapter buffers and stops traversal after bounded read-ahead. SDK history storage and total memory use have separate costs.
- Improve WDB reads, hierarchy lookup and traversal, and bit value formatting.
- Disable FSDB SDK messages to stdout; stderr remains visible. Consumers that need diagnostic or crash isolation must use a process boundary.
- Replace format-specific benchmarks with the verified OPB runner and quick checks.

### Fixed

- Preserve literal punctuation and backslashes in logical names while removing recognized Verilog escape syntax in FSDB and WLF. Keep distinct VCD, FST and FSDB declarations with equal logical paths and report ambiguous lookup.
- Preserve entering state in unbounded traces and scans that start after EOF, without synthetic changes.
- Report confirmed GHW and FSDB source or query limits as `Error::UnsupportedFeature` instead of `Error::Backend`.
- Preserve confirmed SHM initialization failures as `Error::BackendUnavailable` and known native filesystem failures as `Error::Io`. Keep available operation, status, history and tick details in diagnostics; unknown failures remain `Error::Backend`.
- Classify unfinished FST gzip wrappers as `Error::Backend` instead of `Error::Malformed`.

## [1.1.1] - 2026-10-17

### Changed

- Reduce SHM cold point and bounded-window collection for qualified four-state
  wire and integer layouts. Keep ordinary fallback local to each unqualified
  history in a mixed point batch.
- Resolve selected SHM declarations through owned enumeration routes instead of
  importing the full hierarchy on each query.

## [1.1.0] - 2026-10-14

### Added

- Read uncompressed GHW files and shared bytes with the built-in `ghw-native`
  backend, including composite VHDL declarations and the existing query APIs.
- Check native GHW values with independent fixture oracles and execute GHW
  benchmark workloads through the default CI gate.
- Read recorded SHM directories with the optional `shm-lib` backend through a
  compatible Xcelium reader (2021+), using the existing waveform query APIs.
- Add SHM fixture conformance, SDK sweeps, downstream linking checks, and
  controlled benchmark workloads.

- Read WLF files with the optional `wlf-lib` backend through an installed Questa
  SDK, including metadata, declarations and the existing waveform query APIs.
- Add WLF fixture conformance, SDK sweeps, downstream linking checks, and
  controlled benchmark workloads.

### Changed

- Run FSDB checks and benchmarks for each explicitly selected SDK.
- Use optimized builds with debug assertions and overflow checks for fixture
  conformance.

### Fixed

- Classify missing GHW inner-array bounds as malformed data and require oracle
  evidence for every GHW artifact in conformance.

## [1.0.2] - 2026-10-07

### Changed

- Use a pinned Git submodule for fixtures, with tools that support selective payload installation.

### Fixed

- Preserve FSDB record/struct containers separately from SDK scopes with the same path; scope lookup reports ambiguity while both objects remain accessible through traversal.
- Classify conflicting repeated FSDB scope metadata as `Error::Malformed`.

## [1.0.1] - 2026-09-29

### Fixed

- Accept exact decimal and abbreviated FSDB SDK timescales without changing source tick counts.

## [1.0.0] - 2026-09-28

Initial release of Ondas, a read-only Rust library for waveform analysis.

### Added

- Built-in VCD reader, FST reader, and optional FSDB reader backed by the local Verdi SDK.
- Unified metadata and hierarchy inspection, aliases, bit projections, and declaration metadata.
- Point samples, owned traces, streaming scans, candidate times, and conditional queries with early stopping.
- Final-tick state normalization and event occurrence counts, with documented reader limits.
- Fixture-backed conformance tests, performance benchmarks, and automated release checks.

[Unreleased]: https://github.com/kleverhq/ondas/compare/v3.1.1...HEAD
[3.1.1]: https://github.com/kleverhq/ondas/compare/v3.1.0...v3.1.1
[3.1.0]: https://github.com/kleverhq/ondas/compare/v3.0.3...v3.1.0
[3.0.3]: https://github.com/kleverhq/ondas/compare/v3.0.2...v3.0.3
[3.0.2]: https://github.com/kleverhq/ondas/compare/v3.0.1...v3.0.2
[3.0.1]: https://github.com/kleverhq/ondas/compare/v3.0.0...v3.0.1
[3.0.0]: https://github.com/kleverhq/ondas/compare/v2.2.0...v3.0.0
[2.2.0]: https://github.com/kleverhq/ondas/compare/v2.1.0...v2.2.0
[2.1.0]: https://github.com/kleverhq/ondas/compare/v2.0.0...v2.1.0
[2.0.0]: https://github.com/kleverhq/ondas/compare/v1.1.1...v2.0.0
[1.1.1]: https://github.com/kleverhq/ondas/compare/v1.1.0...v1.1.1
[1.1.0]: https://github.com/kleverhq/ondas/compare/v1.0.2...v1.1.0
[1.0.2]: https://github.com/kleverhq/ondas/compare/v1.0.1...v1.0.2
[1.0.1]: https://github.com/kleverhq/ondas/compare/v1.0.0...v1.0.1
[1.0.0]: https://github.com/kleverhq/ondas/releases/tag/v1.0.0
