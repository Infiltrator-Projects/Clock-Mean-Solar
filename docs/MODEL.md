# Reading the Local Mean Solar Clock

The display uses conventional 24-hour fields followed by LMT. Longitude changes the reading by four ordinary minutes for each degree east or west. Mean solar noon is 12:00 in this model. It is not necessarily the instant the actual Sun crosses the meridian.

At 12:00 UTC, longitude 15 degrees east gives 13:00 LMT, while longitude 30 degrees west gives 10:00 LMT. Longitude zero gives 12:00 LMT. A time-zone or daylight-saving change does not change these results.

## Calculation

Convert longitude to 240 seconds per degree and round once to the nearest microsecond, with half units away from zero. Wrap the corrected UTC phase into one day. Derive both the reading and the next whole second or minute from this same phase.

## Limits

This is a mean solar approximation using UTC as a surrogate for Earth rotation time. The interface supplies neither DUT1 nor historical observatory corrections. It is not apparent sundial time. Longitude, not latitude, determines the result. A compatible consumer must supply valid location metadata rather than silently defaulting to Greenwich.

## Background

Before widespread adoption of standard time zones, towns often used local mean time. The offset depended on their meridian rather than a national time standard.

The model is implemented in [clock.hpp](../src/clock.hpp) and checked separately in [reference.hpp](../tests/reference.hpp).
