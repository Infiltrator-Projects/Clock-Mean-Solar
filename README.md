# Local Mean Solar Clock

Local mean solar time (LMT) uses the average daily motion of the Sun and the observer's longitude rather than a political time zone.

At 12:00 UTC, longitude 15 degrees east gives 13:00 LMT, while longitude 30 degrees west gives 10:00 LMT. Longitude zero gives 12:00 LMT. A time-zone or daylight-saving change does not change these results.

## Version 1.0.15

Both display and timer use a single meridian correction rounded to microseconds. An exhaustive minute at one-millisecond intervals tests both settings, including the former 892 ms and 57,963 ms failures.

This freestanding C++20 module implements the existing version 1 clock interface. It has no dynamic imports, startup constructors or runtime library dependencies. The pinned Common checkout supplies the public interface, test loader and packaging helpers. Neither build requires ICU.

## Build and test

Use a Linux checkout with Git, GNU Make, GCC and G++ with C++20 support, binutils, Bash and dpkg.

```sh
git submodule update --init --recursive
make -j4 check
make -j4 audit-authorities
make -j4 sanitise
```

Use `make deb` for portable amd64 and `make native-deb` for a trained native package. The release workflow tests rewrite branches. Publication runs only on main.

[Illustrated guide](docs/GUIDE.pdf) · [Clock model](docs/MODEL.md) · [Benchmarks](docs/COMPARISON.md) · [Verification](docs/VALIDATION.md) · [Packaging](docs/PACKAGING.md) · [Source history](SOURCE.md)
