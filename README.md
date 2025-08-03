# MySharedPtr

A custom `shared_ptr` + `weak_ptr` implementation in modern C++17 with:

- Header-only library (`include/my_shared_ptr.hpp`)
- Custom deleter support
- Weak pointer support (`MyWeakPtr`)
- Thread-safe ref counting using `std::atomic`
- Unit tests and benchmarks
- GitHub Actions CI with Valgrind memory checks

## Build

```bash
mkdir build && cd build
cmake ..
make