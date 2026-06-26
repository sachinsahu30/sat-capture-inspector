# Signal Archive Tools

Signal Archive Tools is a C++17 library and command-line utility for inspecting
binary signal-capture archives produced by test benches, embedded controllers,
and offline diagnostics systems. The library reads channel dictionaries, framed
sample streams, calibration rules, and diagnostic sections, then produces
catalogs, timelines, reports, and compact storage blocks for downstream tools.

The project is meant to be used as a normal offline analysis package. Operators
can run the `sat-inspect` command over a captured `.satx` file to see archive
metadata, enumerate channels, generate a diagnostic report, or recover plausible
records from damaged captures. C++ applications can link the static library and
use the parser, codec, query, report, and recovery APIs directly.

## Features

- Parses `SAT1` signal archives with dictionary, channel, sample, rule, and note
  sections.
- Decodes raw, RLE, delta, and dictionary-backreference sample frames.
- Builds channel catalogs, timeline buckets, query results, reports, and compact
  storage blocks.
- Runs a multi-stage analysis pipeline for calibration, normalization,
  correlation, routing, retention, indexing, forecasting, and audit passes.
- Includes a CLI for summary, catalog, report, and recovery workflows.
- Includes reliability harnesses for parser, codec, and rule-engine entry points.

## Build

```bash
cmake -S . -B build
cmake --build build
```

The primary tool is:

```text
build/sat-inspect
```

A direct compiler build also works on a C++17 toolchain:

```bash
c++ -std=c++17 -Iinclude src/*.cpp src/pipeline/*.cpp tools/sat_inspect.cpp -o sat-inspect
```

## Command-Line Usage

Print archive metadata:

```bash
sat-inspect capture.satx --summary
```

List channels and sample counts:

```bash
sat-inspect capture.satx --catalog
```

Generate a diagnostic report:

```bash
sat-inspect capture.satx --report
```

Scan a damaged capture for recoverable records:

```bash
sat-inspect capture.satx --recover
```

## C++ API Example

```cpp
#include <cstdint>
#include <vector>

#include "sat/archive.hpp"
#include "sat/catalog.hpp"
#include "sat/report.hpp"

void inspect(const std::vector<uint8_t>& bytes) {
  sat::ArchiveParser parser;
  sat::SignalArchive archive = parser.parse(bytes.data(), bytes.size());

  sat::CatalogBuilder catalogs;
  sat::Catalog catalog = catalogs.build(archive);

  sat::ReportBuilder reports;
  sat::DiagnosticReport report = reports.build(archive, catalog);
  (void)report;
}
```

## Archive Model

A signal archive starts with the `SAT1` magic, a version, flags, and a sequence
of typed sections. Sections may appear in any order. The parser preserves valid
records and skips malformed or unknown sections when possible.

| Section | Purpose |
| --- | --- |
| Dictionary | Shared strings used by channels and notes. |
| Channel | Channel id, name, unit, and interpretation flags. |
| Sample | Timestamped encoded frames for a channel. |
| Rule | Optional transformation bytecode for samples. |
| Note | Human-readable diagnostic metadata. |

## Reliability Testing

The repository includes libFuzzer harnesses for the public untrusted-input entry
points. ClusterFuzzLite integration is provided under `.clusterfuzzlite/`; this
is used to continuously test archive parsing, frame decoding, and rule program
execution. Normal users do not need the fuzzing setup to build or run the CLI.
