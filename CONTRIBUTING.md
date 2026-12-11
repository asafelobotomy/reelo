# Contributing to reelo

1. Fork the repository and create a branch from `main`.
2. Make your change and add or update tests. Keep each source file under about 400 lines.
3. Run the tests (Qt 6.5+, libmpv 2, Node 22 and `qmltestrunner`):

   ```sh
   cmake -B build -G Ninja && cmake --build build && ctest --test-dir build
   node --test 'tests/**/*.test.mjs'
   qmltestrunner -import tests/uq/stub -input tests/uq/tst_page.qml
   sh tests/gui/smoke.sh build
   ```

4. Open a pull request describing what changed and why.
