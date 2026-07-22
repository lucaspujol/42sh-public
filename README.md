# 42sh

A UNIX shell written from scratch in C, modeled on `tcsh`. No external libraries —
even `printf` and the string functions are our own.

~8,500 lines of C. Public mirror of a 4-person school project.

## How it works

Input goes through three independent stages:

```
input ──► lexer ──► token stream ──► parser ──► AST ──► evaluator ──► processes
```

- **Lexer** (`src/lexer/`) — turns raw input into 24 typed tokens: words,
  redirections, logical operators, parentheses, control keywords. Each token type
  has its own getter, dispatched through a table. Tokens keep quoting and backtick
  flags so later stages know what to expand.
- **Parser** (`src/parser/`) — recursive descent, one function per precedence level
  (`sequence → logical → pipe → redirect → command`). Produces an AST of 14 node types.
- **Evaluator** (`src/core/execution/`) — walks the tree, one handler per node type.
  Pipes, subshells, and background jobs are set up here with `fork`/`exec`/`dup2`.

## Features

**Control flow** — pipes, `;`, `&&`, `||`, background `&`, parenthesized groups,
`if / then / elif / else / fi`, `while / do / done`.

**Redirections** — `<`, `>`, `>>`, `2>`, `>&`. Heredocs (`<<`) are tokenized but
not executed.

**Builtins** — `cd`, `env`, `setenv`, `unsetenv`, `exit`, `alias`, `unset`, `history`.

**Expansion** — globbing (`*`, `?`, `[...]`), variables, backticks, aliases, and
history events (`!!`, `!n`).

**Variables** — environment, shell-local, and tcsh special variables: `precmd`,
`cwdcmd`, `ignoreeof`, `term`.

**Line editing** — written directly against `termios` in raw mode, no readline.
Cursor movement, Home/End/Delete, history navigation with the arrow keys, `Ctrl+L`
to clear, `Ctrl+T` for a history panel. Keys dispatch through a lookup table of
handlers, same pattern as the lexer and evaluator.

**Prompt** — colored, shows the current path and the active Git branch.

## Our libc (`lib/my/`)

The project forbids most of the standard library, so `lib/my` is our own:
`my_printf` (21 conversions including `%d %s %c %p %o %x %b %f %e %g`, with width,
precision, `*`, and the `-+0 #` flags), string manipulation, number conversion in
arbitrary bases, sorting, memory dumps.
Built as a static `libmy.a` and linked into the shell.

## AST visualizer

`make view` builds a separate binary that prints the token stream and the tree for
any command. It was written to debug the parser and ended up being the fastest way
to explain the project to someone.

```
$ make view
Enter command to visualize: ls -l | grep foo > out.txt && echo ok

=== Abstract Syntax Tree ===
AND
├── PIPE
│   ├── COMMAND: ls -l
│   └── REDIRECT >: out.txt
│       ├── COMMAND: grep foo
│       └── COMMAND:
└── COMMAND: echo ok

=== TOKEN STREAM ===
WORD: ls
WORD: -l
PIPE: |
WORD: grep
...
```

## Tests

`tests/tester.sh` runs 141 cases through both `42sh` and `/bin/tcsh -f`, then diffs
output and exit codes. Tests run 8 at a time in parallel.

```
$ make test
...
Passed: 134/141 tests (95.03%)
```

The remaining failures are edge cases in error message wording and job control.

## Build & run

Needs a C compiler and `make`. `tcsh` is only required for the test suite.

```bash
make        # build ./42sh
make run    # build, run, print exit code, clean
make test   # run the test suite
make view   # build and run the AST visualizer
```

## Layout

```
src/lexer/       tokenizer + one getter per token type
src/parser/      recursive descent, node constructors
src/core/
  execution/     one evaluator per AST node type
  key/           raw-mode line editing handlers
  history/       history storage and ! expansion
  local_vars/    shell-local variables
  special_vars/  precmd, cwdcmd, ignoreeof
  alias/         alias table and expansion
src/utils/       env handling, string and memory helpers
lib/my/          our own libc
bonus/visualize/ token stream + AST printer
tests/           tester.sh and 141 test cases
```
