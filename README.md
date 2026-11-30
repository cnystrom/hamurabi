# Hamurabi

A turn-based city-management game by Chris Nystrom and James (J.R.)
McConnell, ported to C in January 2000 from the classic BASIC
*Hamurabi* game, with some rule changes and comments. Version 1.01.

Chris wrote the C port; James sent back this cleaned-up and expanded
`Hamurabi.cpp` on 31 January 2000, adding the rules header, comments,
function declarations and code cleanup.

`hamurabi-draft.c` is Chris's earlier, unfinished C draft, emailed on
28 January 2000. It is kept here as history. Only the opening report
and the "buy acres" prompt are coded.

## License

Written by Chris Nystrom and James (J.R.) McConnell. Released into the
public domain (Unlicense). See `LICENSE`.

The original 2000 sources had no license. Version 1.0.1 was first
published under GNU GPL 2; in November 2026 the license was changed
to the Unlicense.

## Build

```sh
make
./hamurabi
```

## Changes in 1.0.1 (2026)

Three small fixes so it builds and plays correctly with a modern
compiler. Everything else is as written in 2000.

- Line 56: removed `typedef int bool` (bool is built into C++).
- Line 92: `void main` is now `int main`, returning 0 at the end.
- Line 239: new arrivals were computed with `< 1` (a comparison);
  it now divides by 2, as the comment says.

The unfinished draft builds with warnings and exits after the first
prompt: `gcc -std=c89 -o hamurabi-draft hamurabi-draft.c`

## Play

Each turn is one year. You sell or buy land, feed the people, and plant
acreage. Grain is the currency. Selling all your land ends the game.

## Pages

All of Chris's code: https://nystrom.family/chris/code/
