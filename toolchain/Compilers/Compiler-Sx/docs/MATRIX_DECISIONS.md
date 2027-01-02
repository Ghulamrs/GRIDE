# The matrix types in the language: what is decided

2027-01-01 - G. R. Akhtar

What stage 2 is to build, as settled so far. `docs/REVIEW-matrix-stage1.md` holds the runtime's side.

## Types

| Type | Is |
|---|---|
| `matrix<M,N>` | M rows by N columns of reals; the sizes are whole numbers written in the declaration |
| `matrix<N>` | `matrix<N,1>`: a column of N rows. The two spellings are one type |
| `rotrix` | a rotation, three by three |
| `quat` | a quaternion: the scalar, then the three of its vector |
| `qrotrix` | the builders of quaternions for rotations |

`matrix` is a reserved word. The library is always there; nothing is borrowed with `uses`.

## Operators

| Written | Means |
|---|---|
| `A * B`, `A * x` | the matrix product, where the shapes agree |
| `x * A` | refused: write `~x * A`, which gives a row, `matrix<1,N>` |
| `a * ~b` | the outer product, `matrix<N,M>` |
| `a * b`, two columns | the cross product: three reals give three, two reals give one real, other sizes are refused |
| `p * q`, `q * v` | the Hamilton product of two `quat`; a `quat` turning a `matrix<3>` |
| `a ^ b` | the dot product of two vectors or two `quat`, a `real` |
| `~A`, `~q` | transpose; conjugate |
| `!A`, `!q` | inverse |
| `a \| b` | side by side: two columns make `matrix<N,2>`; `A \| b` is the augmented matrix |
| `a & b` | one above the other: two vectors make the longer vector |
| `?`, `??` | print; a `matrix<3>` prints as the column it is, `~v` on one line |

## Index

- `v[i]` of a single column is a `real`; `(real)` of a `matrix<1,1>` is its one entry.
- `A[i]` is row i, a `matrix<1,N>`; `~A[i]` makes it a vector.

## Lists in braces

- `,` moves to the next column and `;` starts the next row: `{1., 2.; 3., 4.}` is two by two.
- A list that is a single row or a single column fills a vector of either kind, in order.
- A list with both must match the declared rows and columns exactly.
- Nested braces mean the same, an omitted entry is zero, a list may run over several lines.
- A short list is refused, not filled with zeros.

## Casts

Written with the type in brackets before the value.

| Written | Gives |
|---|---|
| `(matrix<3,3>)v` | the cross-product matrix of a `matrix<3>` |
| `(quat)v` | `v` read as a rotation: its direction the axis, its length the angle; a zero `v` turns nothing |
| `(matrix<3,3>)y` of a `real y[3][3]` | a matrix with the array's numbers, `real` or `int`, a copy; any `matrix<M,N>` from `M` rows of `N` |
| `(matrix<3>)w`, `(matrix<1,3>)w` of a `real w[3]` | the same of one row of numbers, as a column or a row |
| `(rotrix)y` of a `real y[3][3]` | the rotation of its first two rows, as `(rotrix)(matrix<3,3>)y` |
| `(quat)w` of a `real w[4]`, a `real w[3]` | four numbers are the quat's own, in its order; three are a rotation, as `(quat)` of a `matrix<3>`; no other length makes one |

An array that does not fill the matrix is refused where its size is declared. Where it is not, as in a function's
argument, the program stops: "An array of 2 rows does not fill a matrix<3,3>". Only an array of numbers converts.

The cast need not be written where the type is required: `x : y`, an argument, a `return`. An array is never made
of a matrix, and a parameter taken by reference is never given an array.

Beside a matrix in an operator an array becomes a matrix too, of the size it is declared with: `x * y`, `y + x`,
`z +: y`, `v / y`. A size that is not declared is the one that fits: a square beside `*` and `/`, the other
operand's size beside `+`, `-`, `=` and `^`. Where more than one size fits, as in the outer product `w * ~b`, in `A | y`
and in `v & w`, an array whose size is not declared is refused, and the cast says it. One row of numbers is a column, as `(matrix<3>)w`, or a row beside a row and for `A & w`. Beside a `quat`
a `real w[4]` is a quat and a `real w[3]` a vector, so `q * w` turns it; where the size is not declared it could be
either, and is refused too. Two arrays have no operators: `y * y` is refused, `(matrix<3,3>)y * y` is not.

## What mathematics cannot answer

The program stops with a message. A positive angle has `-sin` above the diagonal, and the quaternion of an
angle turns as its matrix does.

## Taken at "go ahead", without a word on each

These were proposed to cut the named methods down, and built when the owner said to go ahead with the
implementation. Each is one rule in `shalimar/sema/SemaMatrix.cpp` and can be taken out alone.

| Written | Means |
|---|---|
| `b / A` | the x that solves `A * x = b` |
| `a % b` | what is left of `a` after its part along `b` is taken out |
| `(real)v`, `(real)q`, `(real)A` | length; norm; determinant of a square matrix |
| `(rotrix)v`, `(matrix<3>)q`, `(matrix<3>)R` | a rotation vector to a rotation matrix, and back from either |
| `(rotrix)q`, `(quat)R` | between the two rotation types |
| `(rotrix)A` | a `matrix<3,3>` that has drifted made a rotation again: the first row at length one, the second square to it, the third their cross product; what the third row held is not looked at |
| `(matrix<3,3>)R`, `(matrix<4>)q`, `(quat)m` | the same numbers under the other type |
| `(matrix<M>)v` | a vector cut short or lengthened with zeros |
| `(matrix<N,N>)s` | a number times the identity |

A conversion may also be written as `int(x)` is: `quat(v)`, `matrix<3,3>(v)`.

## What stays named

| Written | Gives |
|---|---|
| `q.slerp(p, t)`, `R.slerp(S, t)` | the turn part of the way from one to the other |
| `A.trace()` | the sum of a square matrix's diagonal |
| `A.col(j)` | column j, a `matrix<M>` |
| `A.invertible()` | 1 or 0, to ask before `!A` |
| `v.diagonal()` | the square matrix with `v` down its diagonal |
| `quat.between(a, b)`, `rotrix.between(a, b)` | the rotation that takes one vector onto the other |
| `rotrix.aboutX(angle)`, `aboutY`, `aboutZ` | the rotrix of a turn about one axis |
| `qrotrix.aboutX(angle)`, `aboutY`, `aboutZ` | the quaternion of a turn about one axis |
| `qrotrix.aboutZYX(angles)`, `aboutZXY(angles)` | three such turns multiplied, the first angle about Z |

## The classes

`classes/` is the project's own copy of `CVector`, `CMatrix`, `CQuat` and `CRotrix`, and is what the C++ of a
converted program is written in. It writes the standard operations as Shalimar does and gives them no name:

| Written | Is | In place of |
|---|---|---|
| `a ^ b` | the dot product of two vectors of one size, or of two quaternions | `dot(a, b)`, `a.dot(b)` |
| `a * b` | the cross product of two vectors of three; of two, a real | `cross(a, b)` |

In C++ `^` binds looser than `+`, `*` and the comparisons, so C++ written for a Shalimar `a ^ b` puts it in
brackets. `tests/matrix/reference` keeps the classes as they were supplied.

## Values

Settled on 2027-01-01, before the stage that makes the programs run.

| Matter | Rule |
|---|---|
| A `matrix` declared without a value | every entry zero |
| A `quat` declared without a value | no turn: 1, 0, 0, 0 |
| A `rotrix` declared without a value | no turn: the identity |
| `B : A` | a copy; B has its own numbers and a later change to A leaves B alone |
| `A[0] : A[1]` | a copy of the row; the rows of a matrix are never shared |
| `f(A)` | the function has its own copy and cannot change the caller's |
| `f(&A)` | the function has the caller's matrix itself, and what it changes the caller sees |
| A matrix given back | written into the caller's variable |

One rule covers every input: a matrix is given as an `int` and a `real` are. In C++ the first input is
`CMatrix<3,3> A` and the second `CMatrix<3,3>& A`.

## A rotrix is made whole

Settled on 2027-01-01. The entries of a rotrix are an angle's sine and cosine, and 0 and 1, and nothing
outside the library writes them.

| Written | Is |
|---|---|
| `rotrix R` | no turn |
| `rotrix.aboutX(angle)`, `aboutY`, `aboutZ` | a turn about one axis |
| `(rotrix)v`, `(rotrix)q`, `(rotrix)A`, `rotrix.between(a, b)` | made by the library from a vector, a quat, a matrix, two vectors |
| `R * S`, `!R`, `~R`, `R.slerp(S, t)` | rotations of rotations |
| `R[i][j]`, `R[i]` | read, as any matrix's |
| `rotrix R : {...}`, `R : {...}` | refused: a rotrix is not written by its entries |
| `R[i][j] : x`, `R[i] : row`, `+:` and `-:` on either | refused |
| `f(R[i][j])`, `f(R[i])` where the input has `&` | refused: the function could write it |

## Printing

| Value | Printed |
|---|---|
| a column | one entry on each line |
| a row | on one line |
| a matrix, a `rotrix` | one row on each line, as an array of rows prints |
| a `quat` | on one line: the scalar, then its vector |

`prec` sets the digits as it does for a `real`.

## At run time

An index outside a matrix stops the program with the message an array gives. What mathematics cannot answer
stops it with the runtime's message, as `tests/matrix/stops.expected` records them.

## Not decided

- A matrix to an array of reals.
- A matrix across to C and C++.
