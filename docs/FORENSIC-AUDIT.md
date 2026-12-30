> Historical record from an earlier revision. Its test paths, dependencies and results belong to that revision. See the [current reference and test scope](reference/COVERAGE.md).

# Review of 1.0.14

Both display and timer use a single meridian correction rounded to microseconds. An exhaustive minute at one-millisecond intervals tests both settings, including the former 892 ms and 57,963 ms failures.

The [baseline](https://github.com/Infiltrator-Projects/Clock-Mean-Solar/tree/37abeec05279c4f2866b724f4356a9bb431d2cbc) module has SHA-256 `6a32a8d042230f977c173c95b08394d541103b76a3590e141f5516cac3c4818e`. Its portable Debian archive has SHA-256 `d471936ec3e3ce55a1d02f459cdfa3164dcb53b887e69c9f5d6075422a743c4e`.

The [regression suite](../tests/clock-contract.cpp) exercises the provider and the public loader. The reference implementation is separate from the production headers. These tests establish agreement with the stated clock model. They do not measure the accuracy of real-world observations.
