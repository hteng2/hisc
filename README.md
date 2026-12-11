<<<<<<< HEAD
# hisc
=======
# Virtual Machine V2 Specification

## Architecture

**Memory**

```
0xffffffff  ┌────────────────────┐
            │ heap             ↓ │
            ├────────────────────┤
            │                    │
            │ ...                │
            │                    │
            ├────────────────────┤
            │ stack            ↑ │
            ├────────────────────┤
            │ constant pool      │
0x00000000  └────────────────────┘
```

**Registers**

| name            | description               |
| --------------- | ------------------------- |
| cz              | 0 (not writable)          |
| pc              | program counter           |
| r0, r1, ..., r9 | general purpose registers |
| ra, rb, rc, rd  | general purpose registers |

## Instructions

All instructions are fixed 32 bits

| id  | name  | option    | operand 1 | operand 2  | operand 3  | description                                                                                |
| --- | ----- | --------- | --------- | ---------- | ---------- | ------------------------------------------------------------------------------------------ |
| 0   | push  | size      | src reg   |            |            | pushes bottom size bytes of src reg to stack                                               |
| 1   | pop   | size      | dest reg  |            |            | pops top size bytes of stack to dest                                                       |
| 2   | alloc |           | addr reg  | size reg   |            | allocates size bytes at addr                                                               |
| 3   | free  |           | addr reg  |            |            | frees addr                                                                                 |
|     |       |           |           |            |            |                                                                                            |
| 4   | load  | size      | dest reg  | addr reg   | offset reg | alignment required, load size bytes at `addr + offset` to dest reg, other bytes zeroed out |
| 5   | store | size      | src reg   | addr reg   | offset reg | alignment required, store bottom size bytes at src reg to `addr + offset` reg              |
| 6   | set   | mask      | dest reg  | val        | val        | copy val1 and val2 to selected bytes, keep other bytes                                     |
| 7   | write | mask      | dest reg  | val        | val        | copy val1 and val2 to selected bytes, zero out other bytes                                 |
|     |       |           |           |            |            |                                                                                            |
| 8   | op1   | op type 1 | dest reg  | val1 reg   | val2 reg   | arithmetic/logic/bitwise operations                                                        |
| 9   | op2   | op type 2 | dest reg  | val1 reg   | val2 reg   | arithmetic/logic/bitwise operations                                                        |
| 10  | if    |           | cond reg  |            |            | if cond reg is 0, skip next instruction                                                    |
| 11  | jmp   |           | loc reg   | offset reg |            | jumps by `loc + offset`                                                                    |
|     |       |           |           |            |            |                                                                                            |
| 12  |       |           |           |            |            |                                                                                            |
| 13  |       |           |           |            |            |                                                                                            |
| 14  | print |           | src reg   |            |            | prints `src`                                                                               |
| 15  | exit  |           | src reg   |            |            | exits and returns `src`                                                                    |

size = 1, 2, 4, 8 bytes

### op type 1

| id  | name      | operation |
| --- | --------- | --------- |
| 0   | int add   | +         |
| 1   | int sub   | -         |
| 2   | int mul   | *         |
| 3   | int div   | /         |
| 4   | int mod   | %         |
| 5   | int eq    | =         |
| 6   | int lt    | <         |
| 7   | int gt    | >         |
|     |           |           |
| 8   | float add | +         |
| 9   | float sub | -         |
| 10  | float mul | *         |
| 11  | float div | /         |
| 12  |           |           |
| 13  | float eq  | =         |
| 14  | float lt  | <         |
| 15  | float gt  | >         |

### op type 2

| id  | name | operation |
| --- | ---- | --------- |
| 0   | bnot | !         |
| 1   | band | &         |
| 2   | bor  | \|        |
| 3   | bxor | ^         |
| 4   | lnot | !!        |
| 5   | land | &&        |
| 6   | lor  | \|\|      |
| 7   | lxor | ^^        |
|     |      |           |
| 8   |      |           |
| 9   |      |           |
| 10  |      |           |
| 11  |      |           |
| 12  |      |           |
| 13  |      |           |
| 14  |      |           |
| 15  |      |           |
>>>>>>> 4387f4d (initial commit)
