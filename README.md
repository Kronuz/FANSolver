# FANSolver

![FANSolver solving an equation, with plots of the function and its derivative](screenshot.png)

The numerical analysis course project I refused to make boring: an MFC program (Visual C++
6.0) behind a custom bitmap-skinned interface. It solves equations five ways (Newton-Raphson,
secant, bisection, fixed point and false position), differentiates the expression you type
symbolically, plots both, solves matrices, and fits Lagrange interpolations and regressions
through points you click.

- The source is at the top level (the project was called `COOLWIN` while I wrote it).
- `bin/`: the 1999 build with its skin bitmaps.

## Run it

On Windows, or with [Wine](https://www.winehq.org): `bin/FANSolver.exe`. The matrix screen
needs Microsoft's FlexGrid control (`MSFLXGRD.OCX`) registered; it shipped with my original
download but is Microsoft's to distribute, so it is not in this repository.

## Read more

[FANSolver](https://kronuz.github.io/projects/early-work/fansolver/) on my blog.

Part of my [early work](https://kronuz.github.io/projects/early-work/), the projects from my first website, recovered from an old backup.

Released under the MIT license, see `LICENSE`.
