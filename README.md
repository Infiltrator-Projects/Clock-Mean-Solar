# Local Mean Solar Clock

Local mean solar time follows a fictitious uniformly moving Sun. It retains longitude continuously, unlike a zone clock whose borders can follow political boundaries. East is positive. West is negative.

The InfiltratorOS clock resource `mean-solar` implements the rules in the [Local Mean Solar Clock manual](docs/GUIDE.pdf). The PDF includes the historical convention, calculations, numerical limits, worked examples, vocabulary, public interface, reconstruction procedure and tests.

- [History, cultural use and regional variants](docs/HISTORY.md) · also in the [manual](docs/GUIDE.pdf#page=12) from page 12
- [Source history](SOURCE.md)

## Build and verify

Use a native GNU/Linux C++20 toolchain with Make, Bash and binutils. The public declarations are included. No Common source checkout or third-party development library is required for a normal build or test.

```sh
make -j2
make check
make audit-authorities
make sanitise
```

The portable resource is `build/Local Mean Solar Clock.so`. Use `make deb` in a clean Git checkout for the portable Debian package or `make native-deb` for profile-guided compilation. The existing release workflow retains its source and Common revision identities.

## Model boundary

This uniform approximation treats the input as the Greenwich reference. No time zone, equation of time, observed rotation correction or atmospheric parameter is added.

## Installed files

The portable and native packages install `/System/Libraries/Clocks/Local Mean Solar.so` and `/System/Resources/Manuals/Clocks/Local Mean Solar.pdf`. The package identifier remains `clock-mean-solar`.
