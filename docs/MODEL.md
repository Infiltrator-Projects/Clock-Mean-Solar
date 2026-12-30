# Local Mean Solar Clock · model

[Reference manual, reconstruction and verification (PDF)](GUIDE.pdf)

Local mean solar time follows a fictitious uniformly moving Sun. It retains longitude continuously, unlike a zone clock whose borders can follow political boundaries. East is positive. West is negative.

Earth’s nominal daily rotation is 360 degrees in 86400 seconds. Each degree therefore contributes 240 seconds. Multiply the longitude by 240000000 and round once to the nearest microsecond, ties away from zero. Add to U reduced modulo D, then wrap and split into sexagesimal fields. Invert by subtracting the same shift. Use ordinary minute and second grids.
