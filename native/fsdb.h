#ifndef ONDAS_FSDB_H
#define ONDAS_FSDB_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Private ABI. No SDK definitions cross this boundary. All calls are serialized
 * by the Rust adapter. No C++ exception escapes. Strings are UTF-8 names, while
 * waveform string values are byte sequences. Borrowed output lasts until the
 * next call on its owner; Rust copies it before unlocking or calling visitors. */
typedef struct ondas_fsdb ondas_fsdb;
enum { OFS_UNSUPPORTED, OFS_BITS, OFS_REAL, OFS_STRING, OFS_EVENT };
/* Composite containers remain distinct from SDK scopes at the same path. */
enum { OFS_SCOPE, OFS_UPSCOPE, OFS_VAR, OFS_COMPOSITE_SCOPE };

typedef struct {
    uint64_t id;
    uint32_t entry, encoding, width, direction, is_constant, has_range, packing, is_hidden;
    int64_t msb, lsb;
    const char *name, *kind, *definition, *type_name;
    size_t enum_count;
    uint32_t verilog_name; /* Nonzero when SDK metadata establishes Verilog spelling rules. */
    uint32_t datatype;
} ondas_fsdb_decl;

typedef struct {
    uint64_t first, last;
    uint32_t has_variables;
    const char *scale, *writer, *date;
} ondas_fsdb_meta;

typedef struct {
    uint64_t tick, id;
    uint32_t encoding;
    const uint8_t *data;
    size_t len;
} ondas_fsdb_value;

/* Errors are copied into the caller's NUL-terminated error buffer. Open/probe/
 * begin return 0 on success. Errors: -1 reader, -4 unsupported feature.
 * Next returns 1 for a record, 0 for EOF, or a negative error status.
 * Closing also releases an active traversal. */
int ondas_fsdb_probe(const char *, int *, char *, size_t);
int ondas_fsdb_open(const char *, int metadata_only, ondas_fsdb **, char *, size_t);
void ondas_fsdb_close(ondas_fsdb *);
void ondas_fsdb_metadata(ondas_fsdb *, ondas_fsdb_meta *);
size_t ondas_fsdb_decl_count(ondas_fsdb *);
void ondas_fsdb_declaration(ondas_fsdb *, size_t, ondas_fsdb_decl *);
void ondas_fsdb_enum_variant(ondas_fsdb *, size_t, size_t, const char **, const char **);
int ondas_fsdb_begin(ondas_fsdb *, const uint64_t *, size_t, uint64_t, uint64_t, char *, size_t);
/* Bit records are validated/normalized directly into caller-owned storage.
 * Other record bytes are borrowed until the next SDK call. */
int ondas_fsdb_next(ondas_fsdb *, ondas_fsdb_value *, uint8_t *, size_t, char *, size_t);
/* Selected signals must already be loaded by begin. Returns 1 for a value,
 * 0 before the first state, -1 on error. tick is meaningful only when changed
 * is set. Bit bytes are borrowed until the next call on the reader. */
int ondas_fsdb_sample_bits(ondas_fsdb *, uint64_t, uint64_t, uint32_t, uint32_t,
                           ondas_fsdb_value *, int *, char *, size_t);
void ondas_fsdb_end(ondas_fsdb *);

#ifdef __cplusplus
}
#endif
#endif
