# Hamurabi

A turn-based city-management game, ported to C by Chris Nystrom in
January 2000 from the classic BASIC *Hamurabi* game, with some rule
changes and comments. Version 1.01.

James (J.R.) McConnell sent back this cleaned-up `Hamurabi.cpp` on
31 January 2000. Chris is the author; James's cleanup is gratefully
acknowledged.

`hamurabi-draft.c` is Chris's earlier, unfinished C draft, emailed on
28 January 2000. It is kept here as history. Only the opening report
and the "buy acres" prompt are coded.

The 2000 sources did not include a license, and none has been added.

## Build

The 2000 `Hamurabi.cpp` is mostly C with C++-style comments. It builds
as C with gcc 14.2:

```sh
gcc -x c -std=gnu89 -o hamurabi Hamurabi.cpp
./hamurabi
```

Modern g++ does not compile it as-is: `typedef int bool` clashes with
C++, and `void main` is not allowed. To build with g++, drop that
typedef, change `void main` to `int main`, and return 0 at the end of
`main`.

The draft builds with warnings (`void main`, `gets`) and exits after the
first prompt:

```sh
gcc -std=c89 -o hamurabi-draft hamurabi-draft.c
```

## Play

Each turn is one year. You sell or buy land, feed the people, and plant
acreage. Grain is the currency. Selling all your land ends the game.

## Pages

All of Chris's code: https://nystrom.family/chris/code/
