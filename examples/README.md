# Examples

A FIX server and a client that talk to each other, for each version, and one with both versions in the same engine. They
are built with the project, each pair runs as the test `example.<folder>`, and they go in the installed package, from where
they build with `find_package(falconfix)`.

| File | |
|---|---|
| `fix42/` | FIX 4.2 |
| `fix44/` | FIX 4.4: the place to start from, with the explanation of the code |
| `multi/` | FIX 4.2 and 4.4 in the same engine |
| `CMakeLists.txt` | The build, in the repository and from the package |
| `run_pair.py` | Runs the server and the client of a folder together, as the test does |
