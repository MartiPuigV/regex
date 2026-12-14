# Regex engine implementation

Simple regex engine using thompson NFA and epsilon closure.

Supports all basic operators `*`, `.`, `|`, `?` and `+`.
Supports character ranges `[a-z]`. Will match using ascii values of characters as bounds.
Bounds are swapped if inverted by accident. This means `[a-Z]` gets swapped to `[Z-a]` since
`ascii(Z) < ascii(a)`, and the range will also accept characters ``` [\]^_` ``` as they are
in the range within their ascii values.

Supports 4 macros:
\a : any alphanumerical, i.e. `[a-zA-Z0-9]`
\U : any uppercase, i.e. `[A-Z]`
\l : any lowercase, i.e. `[a-z]`
\d : any digit, i.e. `[0-9]`

Lacks group lookback (parenthesis are used only to apply operators to groups of characters).
Lacks counted repetitions (e.g. `a{4}`).
Lacks many more modern regex features I'm not even aware exist.

