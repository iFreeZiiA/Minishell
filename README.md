# Minishell

A small shell written in C, modelled on `bash`. Project of the 42 school, made
by M-Jorda and Alexandre Arroyo.

## Features

- Interactive prompt with history (GNU readline)
- Execution through `PATH`, or with a relative or absolute path
- Single and double quotes, `$VAR` and `$?`
- Redirections `<`, `>`, `>>` and here-documents `<<`
- Pipelines of any length
- `&&`, `||` and parentheses for subshells
- `*` wildcard in the current directory
- Builtins: `echo -n`, `cd`, `pwd`, `export`, `unset`, `env`, `exit`
- `Ctrl-C`, `Ctrl-D` and `Ctrl-\` behave as in `bash`

Not supported: `;`, `&`, backslash escaping, `${VAR}`, `$(command)`.

## Build

Requires a C compiler, `make` and the readline development files
(`libreadline-dev` on Debian and Ubuntu).

```sh
make
./minishell
```

## How it works

1. **Lexer** (`mandatory/parser/lexing`): splits the line into tokens, keeping
   quotes inside the words.
2. **Syntax check** (`mandatory/parser/parsing/validate`): rejects invalid
   token sequences.
3. **Parser** (`mandatory/parser/parentheses`): recursive descent that builds a
   tree of commands, pipes, `&&`, `||` and groups.
4. **Expansion** (`mandatory/executor/expand_*.c`): variables, field splitting,
   wildcards and quote removal, right before execution.
5. **Executor** (`mandatory/executor`): walks the tree, forks, connects pipes
   and applies redirections.

## Tests

The test suite compares the output and exit status with `bash`, and can check
memory and file descriptors with valgrind.

```sh
python3 tests/run_tests.py
python3 tests/run_tests.py --valgrind
```
