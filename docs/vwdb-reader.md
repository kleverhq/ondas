# VWDB recording selection and cursor ownership

`native/vwdb.cpp` and `src/backends/vwdb.rs` define the reader adapter. Ondas qualifies recordings by reading their values through the selected native ABI. The presence of the reader library alone gives no guarantee about a recording or a reader release.

## Select the recording directory

Open the directory that contains `vwdb_info.json` and the native design components. Older recordings can use a `.shm` suffix. The native layout takes priority over the suffix. A combined recording can contain a separate SHM directory. Some SystemC recordings store digital histories there. Select that directory with the SHM reader to access those histories, using its own time grid.

Ondas returns `UnsupportedFeature` when the native hierarchy reaches its traversal depth limit of 256. Native array containers are visible scopes. The first numeric index of a confirmed array uses a typed component. Its parent is the container's parent. When a container already has an index, its children keep separate native name components. Native names can contain literal brackets or backslashes. A VHDL architecture can have an empty root component. Its logical path starts with `""`. Declaration identity is local to an opened hierarchy. Each declaration has a separate signal handle because the reader has no qualified alias key.

## Keep the selected runtime separate

The build stores the absolute reader path under `XCELIUM_HOME`. The shim resolves that path and loads the reader on first use. A new process follows changes to a symlink on the selected path. A process that already loaded the reader keeps it for its lifetime. Select an installation by its canonical path for a fixed deployment. Some native entry points have the same exported names as the SHM reader. A local, deep-bound load and handle-scoped symbol lookup keep each reader's calls on its own ABI. The shim needs a compatible system C++ runtime and zlib. A failed runtime load returns `BackendUnavailable`. The reader can write a diagnostic log in the working directory.

## Traverse selected histories in time order

Ondas copies the declaration tree and records native enumeration routes. A query resolves its selected declarations through those routes. Keep the recording unchanged and available while its waveform is open. One native VWDB session per process can remain open between queries. Acquiring a different session closes the previous one and suspends its active traversal. This also applies to a metadata-only open of the same recording. On resumption the adapter reopens the recording and advances each cursor past its consumed observations. The source ordinal distinguishes writes that share a tick and sequence number.

The adapter merges cursors by tick and sends copied batches to the common normalizer. Rust invokes user callbacks with the SDK lock released. The first batch holds up to 64 records. Later batches hold up to 1024. Each batch stops after 64 KiB of copied payload, with one record allowed to cross the threshold. A whole-bit point positions the selected histories at the requested tick and examines preceding completed ticks to find the latest change. A selection can reuse its last whole-bit point result at the same time. A whole-bit scan or query with a nonzero start establishes state before the window and then reads its records in order. A batch over explicit times reads the selected histories from the beginning through the last requested tick. Queries with events, reals, strings, slices or computed signals establish state by reading their selected histories from the beginning. A finished query or an early stop releases its cursors and unloads its histories. A native read failure closes the session even when a callback stops earlier in the batch. A reported decode failure or callback unwinding also closes the session. The adapter processes ready timer and idle events after copying declarations, unloading histories or closing the session so the SDK can reclaim handle slots. The SDK can retain the allocated pool capacity.

A seek-based query can skip earlier records. It reports failures from loading and positioning selected histories and from reading and decoding the visited records.

## An unavailable interval removes the held value

Point and batch samples and query contexts report Missing for persistent values while an explicit gap is active. Event counts reflect recorded occurrences and are zero in a gap. After a gap, the first observed value establishes state with unknown change time. A scan or trace returns `UnsupportedFeature` if a selected persistent result loses known state inside the range. Its records carry values and have no representation for that transition. An earlier successful scan callback remains valid. An interval that starts after the loss can have an absent initial value. A candidate time scan can visit the ticks that mark the loss and restoration of the value.

The reader exposes recorded bit representations, qualified enum keys, binary64 reals, binary32 reals widened to binary64, ASCII strings, and recorded event occurrences. An enum with byte-aligned codes and no logical width exposes the recorded code bytes as bits. Its declaration keys use the same representation. A declared type or width reflects the recording's representation. Source-language types can have a different width. Unsupported value classes retain their declarations.

VWDB uses the same quoted string transport as SHM for native character values and arrays. The native formatter can omit NUL bytes in arrays. A scalar NUL can be represented by a byte escape. The cursor marks unavailable values separately from the formatted empty string. A dynamic SystemVerilog string can be absent from VWDB. If its history is in the SHM component of a combined recording, open that component with the SHM reader.

Source metadata provides the timescale and recorded bounds. Writer, date and comments remain absent.
