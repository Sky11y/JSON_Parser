# JSON Parser

## Introduction

Parses/Investigates the validity of a given json file and throws an error if the file is not valid.
Notice. WIP, don't use for realz.

## Restrictions

- Doesn't yet provide the line or the type of the error.
  - on todo list
- There's still some cases where it might segfault or have UB.
  - on todo list
- Currently only finds the first error and exist the program.
  - might provide a error list later on.
  - Basically this would: a) write the error found b) skip the current line, and c) try to parse the next line.
  - Probably some limit to how many errors allowed.

## How to use it

- Clone the repository
- Build with `g++ main.cpp json.cpp -o json-parser`
- Usage
  - `json-parser filename`. Note. Doesn't have to be .json file (at least for now).
  - `cat file | json-parser`.
