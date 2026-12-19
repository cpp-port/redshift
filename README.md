# Redshift external build

Builds the pinned cpp-port Redshift library source used by Ambient.
The pin tracks the ca2 library API in the collection, including its
gamma-state checks. CMake verifies the archive hash before compiling.

```sh
cmake -S . -B build/release -DCMAKE_BUILD_TYPE=Release
cmake --build build/release --target redshift_build
cmake --install build/release --prefix build/install
```

The library uses Windows GDI, macOS Quartz, or the X11 RandR backend
on Linux, FreeBSD, OpenBSD, and SunOS. X11 builds require the XCB and
XCB RandR development libraries. Set `-DREDSHIFT_X11=OFF` for a build
that reports gamma adjustment unavailable, including native Wayland.
The install puts libraries in `binary` and public headers in `include/redshift`.

The Xcode wrapper retains Ambient's existing project, target, and product
IDs and delegates the dylib build to CMake. It needs CMake on Xcode's PATH.
The checked-in public headers preserve the existing workspace include path.
For an offline build, point `REDSHIFT_ARCHIVE` at the same verified archive.
