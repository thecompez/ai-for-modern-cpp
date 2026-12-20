# Standard library modules: Linux build benchmark

The benchmark isolates standard library access. Both variants use the same
C++23 Release workload: eight equivalent worker translation units use
`vector`, ranges sort, accumulation and formatting. The same entry point uses
`<print>` in both modes. It checks identical runtime output. The module path
includes its necessary dependency scanning and BMI generation; the pure
header path has no modules to scan.

Run with a fresh, isolated build root and one matched GCC/stdlib and Ninja
installation. Make that installation's runtime libraries available first if
they are not in the system loader search path.

```sh
cmake -DCXX=/absolute/path/to/g++-16 -DNINJA=/absolute/path/to/ninja \
  -DRUN_ROOT="$PWD/out/stdlib-benchmark" -DREPETITIONS=3 -DPARALLEL_JOBS=4 \
  -P examples/stdlib-modules/benchmark/run.cmake
```

The runner alternates mode order between samples. For each mode/job count,
it configures independently, times a build from a clean build tree, repeats a
no-op build, and changes one worker source before timing an incremental
build. Every sample checks that the result matches the other builds.
Configuration, test execution and runtime are outside the wall-time samples.
Here “cold” means no previous artifacts or BMIs in that build tree, not an
OS cache flush. The incremental case retains the standard BMI.

`results.csv` records elapsed wall time in microseconds, the maximum compiler
invocation RSS in KiB via Linux `wait4` (not aggregate parallel memory),
observed BMI compiler elapsed microseconds (part of cold wall time, not
additional), total BMI size rounded up to KiB, and executable bytes.
A no-op with no compile records zero compiler RSS. The runner saves the
verbose build logs and timestamp-free compiler duration/RSS traces in its output
tree; it does not change any production build setup.

## Measured results

Debian 13 x86-64, Linux 6.18.64, Intel Xeon Platinum 8573C; GCC/libstdc++
Debian `16.2.0-8`, CMake `4.5.1`, Ninja `1.13.2`. This is a shared
environment, not a dedicated benchmark host; Wasm qualification on another
logical CPU overlapped part of the run. Neither run order nor OS cache state
was fully controlled. The table reports medians of three repetitions per cell.
See the [raw results](linux-gcc16.2-results.csv).

| Jobs | Access | Cold s | Incremental s | No-op ms | Cold peak KiB | Incremental peak KiB | Cold BMI s | BMI KiB | Binary bytes |
| ---: | --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 1 | headers | 49.989 | 5.995 | 8.0 | 240976 | 240740 | 0.000 | 0 | 224816 |
| 1 | modules | 57.154 | 4.627 | 18.7 | 402696 | 251508 | 7.180 | 31038 | 224824 |
| 4 | headers | 16.014 | 5.508 | 11.1 | 240964 | 240864 | 0.000 | 0 | 224816 |
| 4 | modules | 21.565 | 5.828 | 13.6 | 402716 | 251428 | 6.619 | 31038 | 224824 |

This workload does **not** show a general compile-time win: with imports,
cold builds took 14.3% more time at one job and 34.7% more at four jobs, and the peak
compiler invocation used about 67% more memory in both cold configurations.
With a reused BMI and one changed TU, imports took 22.8% less time in the serial
case; at four jobs, they took 5.8% more time than headers. The no-op and
binary-size differences do not establish a product benefit. This is one small
synthetic workload, not evidence about larger codebases or different toolchains.
