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

`make bonus` builds the same binary: `&&`, `||`, parentheses and `*` are
already part of it.

Not supported, as the subject does not ask for them: `;`, `&`, backslash
escaping, `~`, `${VAR}`, `$(command)`, `$0` and other special parameters,
`<<<`, and assignments without `export` (`A=1`).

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

Run every test suite at once:

```sh
make test                          # all suites
./test_all_commands.sh --valgrind  # also checks memory and file descriptors
```

- `tests/run_tests.py`: compares output and exit status with `bash`.
- `compare_bash_minishell.sh`, `test_strict_comparison.sh`: more comparisons.
- `tests_crash_candidates*.sh`, `crash_hunter.sh`, `debug_crash_hunter.sh`:
  edge cases that must not crash or hang.
- `test_sigquit_advanced.sh`: `Ctrl-\` on a running command.

`test_bash_reference.sh` only records how `bash` behaves, and
`test_sigquit.sh` describes a manual check: neither is part of `make test`.
