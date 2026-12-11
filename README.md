# Arbitrary Precision Calculator

A command-line calculator implemented in C that performs arithmetic operations on large integers beyond the range of standard built-in integer data types. Numbers are represented using a doubly linked list, with each node storing a decimal digit.

## Features

- **Addition** – Add two arbitrarily large integers.
- **Subtraction** – Subtract one large integer from another.
- **Multiplication** – Multiply large integers using a digit-by-digit multiplication algorithm.
- **Division** – Perform integer division on large integers.
- **Negative Number Support** – Handle positive and negative operands.
- **Input Validation** – Validate operands and arithmetic operators before performing calculations.
- **Dynamic Memory Allocation** – Allocate memory dynamically for linked-list nodes based on operand size.

## Technologies Used

- C Programming Language
- Data Structures and Algorithms
- Dynamic Memory Allocation
- Pointers and Structures
- Command-Line Arguments

## Usage

```bash
./apc.exe <operand1> <operator> <operand2>
```

### Supported Operators

| Operator | Operation |
|---|---|
| `+` | Addition |
| `-` | Subtraction |
| `x` | Multiplication |
| `/` | Division |

### Examples

```bash
./apc.exe 12345678901234567890 + 98765432109876543210
./apc.exe 98765432109876543210 - 12345678901234567890
./apc.exe 12345678901234567890 x 9876543210
./apc.exe 98765432109876543210 / 1234567890
```

Use `-h` to display usage information.

## Working Principle

- Each operand is converted into a doubly linked list, with each node storing one decimal digit.
- Arithmetic operations are performed directly on the linked-list representations.
- The result is stored in another doubly linked list and displayed as a decimal number.

## Build and Execution

Build the project using the provided Makefile:

```bash
make
```

Run the calculator:

```bash
./apc.exe <operand1> <operator> <operand2>
```

Display help:

```bash
./apc.exe -h
```

## Limitations

- Supports integer arithmetic only; floating-point numbers are not supported.
- Division produces an integer quotient without a fractional part.
- Only one arithmetic operation can be performed per execution.
