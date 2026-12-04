# Reproducible benchmark

Build in Release mode so results represent optimized code.

~~~sh
cmake -S . -B build-bench -DCMAKE_BUILD_TYPE=Release -DBETACALENDARS_BUILD_BENCHMARKS=ON
cmake --build build-bench --config Release --parallel
./build-bench/calendar-benchmark 200000
~~~

For a multi-configuration generator use build-bench/Release/calendar-benchmark
(or its .exe equivalent). The optional integer argument is 100–10000000.
The CSV output includes operation, iteration count, elapsed milliseconds and
a checksum that consumes each computed result. Four workloads measure ISO
week round trips, JDN round trips, fixed month grids and business-day counts.
Each iteration checks basic correctness; this is not a substitute for the
regression suite.

CI runs a small smoke workload and reports a larger Linux GCC sample in
the job log. Timings depend on hardware, compiler, build flags and load.
Run multiple samples on an idle machine and report the median with the
environment; no performance threshold or cross-machine speed guarantee is
claimed. The benchmark is opt-in and is not installed in portable packages.
