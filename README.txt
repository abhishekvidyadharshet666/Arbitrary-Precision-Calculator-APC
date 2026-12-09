ARBITRARY PRECISION CALCULATOR (APC)

Files:
  main.c  - command-line validation and operation selection
  apc.h   - doubly linked-list structure and declarations
  apc.c   - linked-list helpers, operand validation, comparisons
  add.c   - addition
  sub.c   - subtraction
  mul.c   - multiplication
  div.c   - integer division (quotient only)
  Makefile - build instructions

Build:
  make

Run:
  ./apc operand1 operator operand2

Examples:
  ./apc 12345678901234567890 + 98765432109876543210
  ./apc 1000 - 23
  ./apc 123456789 x 987654321
  ./apc 100 / 7

Supported operators: +, -, x, X, /
Operands may be signed decimal integers. Division returns the integer quotient
(truncating the fractional part). Division by zero and invalid inputs are rejected.
