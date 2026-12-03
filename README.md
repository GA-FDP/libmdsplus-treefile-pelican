# libmdsplus-treefile-pelican

> **Retired (December 2026). This repository is archived.** It has no consumer left:
> fdp-core 1.42.0 reads `pelican://` trees with stock conda-forge `mdsplus` and the
> `mdsip-pelican` plugin from [GA-FDP/xrdoss-mdsplus](https://github.com/GA-FDP/xrdoss-mdsplus).
> The upstream `TreeFileIo` seam it relied on (MDSplus/mdsplus#3062) was closed unmerged.

An out-of-tree **MDSplus tree-file backend** that lets MDSplus open trees
addressed by `pelican://` URLs (and other [libfdpio2](https://github.com/GA-FDP/libfdpio)
transports), with **no changes to and no dependency added to MDSplus core**.

It builds a single loadable library, `libMdsTreeFilePELICAN.so`, that MDSplus'
`treeshr` loads on demand.

## How it fits together

Upstream MDSplus has a pluggable tree-file I/O seam (`TreeFileIo`, contributed
in [MDSplus/mdsplus#3062](https://github.com/MDSplus/mdsplus/pull/3062)). When a
tree path carries a URL scheme such as `pelican://…`, `treeshr` resolves a
backend by image name — `MdsTreeFile<SCHEME>` (`pelican://` →
`libMdsTreeFilePELICAN.so`) — and calls its exported `FileIo` symbol to obtain a
vtable of `open/close/read/write/lseek/lock` operations. Paths with no scheme
use MDSplus' built-in syscall backend, unchanged.

This package provides the `pelican://` backend: a thin adapter that wraps the
`fdpio_*` API from libfdpio2 and advertises itself as a read-only,
non-memory-mappable source.

```
MDSplus treeshr (TreeFileIo seam)
        │  loads "MdsTreeFilePELICAN" for pelican:// trees
        ▼
libMdsTreeFilePELICAN.so   ← this repo
        │  wraps fdpio_open/read/lseek/close
        ▼
libfdpio2  →  XRootD / Pelican
```

## Using it

Install the package (it ships `libMdsTreeFilePELICAN.so` into `<prefix>/lib`)
alongside MDSplus and libfdpio2. MDSplus' loader finds the backend on
`MDSPLUS_LIBRARY_PATH`, the dynamic-loader path, or `<prefix>/lib`. No
registration step is needed — opening a `pelican://` tree triggers the load.

## The vendored header

`include/treefileio.h` is a **vendored copy** of MDSplus' `treeshr/treefileio.h`
(the plugin ABI contract), so this repo builds without an MDSplus install that
ships the header. Once an MDSplus release installs `treefileio.h` to
`<prefix>/include`, this copy can be dropped in favor of the installed one. Keep
the copy in sync with upstream if the ABI changes.

## Build

```bash
pixi run build      # configure + build into ./build
pixi run install    # install libMdsTreeFilePELICAN.so into $CONDA_PREFIX/lib
```

Requires `libfdpio2` (provides `<fdpio.h>` and `fdpio2.pc`).

## Packaging

A conda package (`libmdsplus-treefile-pelican`, channel `ga-fdp`) is built by
`build_package.sh` via `rattler-build`; CI publishes on `release-*` tags. The
package depends on `libfdpio2` only — it links no MDSplus library (it is loaded
by MDSplus at run time, not linked against it).

## License

Apache-2.0.
