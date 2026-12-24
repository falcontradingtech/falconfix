# Contributing

Thank you for helping. For anything larger than a fix, open an [issue](https://github.com/falcontradingtech/falconfix/issues)
first, so that we agree on the way before you write it.

## The steps

1. Fork the repository and create a branch from `main`: `fix/session-timeout`, `feature/...`, `docs/...`.
2. Build it and run the tests, as in [`README-BUILD.md`](README-BUILD.md).
3. Make the change, with its tests, and update the documents it touches.
4. Open the pull request, with what it changes and why, and the issue it closes (`Closes #123`).

The pull request is built and tested on Linux, Windows and macOS, and the coverage goes to Codecov. You need only one of
the systems: say in it where you ran the tests.

## What we ask of a change

- **It builds without warnings and every test passes.**
- **It has tests**: what works, what fails and the limits. A correction comes with a test that fails without it.
- **The generated code is not edited**: it is written by the build. Change the generator, `falcongen/`, or
  `tests/generators/` for its tests. `python falcongen/compare.py` shows what your change does to it.
- **The session does not get slower.** When you touch the way of a message, compare `codec_bench` or the benchmark of the
  part you changed, before and after, and put the numbers in the pull request.
- **No new dependency** without talking about it first.
- **A commit does one thing**, and its first line says what, as an order: `Refuse a Logon outside the schedule`.

## The code

C++20, and Python 3.9 for the generator. A new file starts with the two lines of the license, as the others.

- A function of one statement stays on one line. `else`, `else if` and `catch` start on the line below the `}`.
- Classes in `PascalCase`, functions in `camelCase`, members `m_camelCase`, files in `snake_case`.
- In the session, the connections and the store, functions are `noexcept` and return `FFStatus`: exceptions are only for
  a mistake in the settings.
- The session is one for every version of FIX. What differs between them is in `session_rules.h`, not in a copy.

`.clang-format` is close to this style. Use it on the lines you change, not on whole files: the older ones do not follow
it, and the change would be lost among the rest.
